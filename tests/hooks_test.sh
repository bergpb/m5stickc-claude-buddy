#!/usr/bin/env bash
# Tests for claude-stick.sh, with a fake mosquitto_pub and temporary folders: make test
# Nothing is sent to the broker, and ~/.claude is not touched.
cd "$(dirname "$0")/.." || exit 1
T=$(mktemp -d) || exit 1; trap 'settle; rm -rf "$T"' EXIT
mkdir -p "$T/bin" "$T/home" "$T/run" "$T/config"
install -m 755 claude-stick.sh "$T/claude-stick.sh"
cat >"$T/bin/mosquitto_pub" <<'F'
#!/usr/bin/env bash
# saves the arguments and the last message of each topic. 192.0.2.9 does not answer, and a file named slow delays one message
echo "$*" >>"$FAKE/args"
while [ $# -gt 0 ]; do case $1 in
  -t) topic=$2 ;;
  -n) ! grep -q 192.0.2.9 "$XDG_CONFIG_HOME/mosquitto_pub"; exit ;;
  -s) cat >"$FAKE/msg.$$"; rm "$FAKE/slow" 2>/dev/null && sleep 0.5; mv "$FAKE/msg.$$" "$FAKE/${topic//\//_}" ;;
esac; shift; done
F
chmod +x "$T/bin/mosquitto_pub"
export FAKE=$T PATH=$T/bin:$PATH HOME=$T/home XDG_RUNTIME_DIR=$T/run XDG_CONFIG_HOME=$T/config
unset CLAUDE_CONFIG_DIR CLAUDE_STICK_TOPIC
STICK=$T/claude-stick.sh S=$T/run/claude-stick
checks=0 failures=0

is() { # description, expected, got
  checks=$((checks + 1))
  [ "$2" = "$3" ] && return
  failures=$((failures + 1)); printf 'FAIL %s\n       expected: %s\n       got:      %s\n' "$1" "$2" "$3"
}
settle() { while pgrep -f "$T/claude-stick.sh" >/dev/null; do sleep 0.05; done; }  # the hooks publish in the background
reset() { rm -rf "$S/s" "$S/count.json"; }
# event, extra JSON, session. Claude Code reads the output and the exit code, so both are checked on every event
ev() {
  local out
  out=$(jq -nc --arg e "$1" --argjson x "${2:-null}" --arg s "${3:-s1}" '{hook_event_name: $e, session_id: $s} + ($x // {})' | "$STICK" hook 2>&1; echo "rc=$?")
  is "$1: no output, exit 0" "rc=0" "$out"
}
# description, expected "total run wait | ask heart done" in the last message that the hooks published by themselves
state() {
  settle
  is "$1" "$2" "$(jq -r '"\(.total) \(.run) \(.wait) | \(.ask) \(.heart) \(.done)"' "$T/claude_state")"
}
ago() { # makes a saved time of session s1 older: field, seconds
  jq -c --arg f "$1" --argjson n "$2" '.[$f] -= $n' "$S/s/s1.json" >"$T/old.json" && mv "$T/old.json" "$S/s/s1.json"
}
Q='{"tool_name":"AskUserQuestion"}' B='{"tool_name":"Bash"}'

sessions() {
  reset
  ev SessionStart;              state "a new session is open, not active" "1 0 0 | 0 0 0"
  ev UserPromptSubmit;          state "a prompt makes it active" "1 1 0 | 0 0 0"
  ev SessionStart;              state "compacting keeps it active" "1 1 0 | 0 0 0"
  ev SessionStart "" s2;        state "two sessions" "2 1 0 | 0 0 0"
  ev Stop;                      state "a short turn ends with no party" "2 0 0 | 0 0 0"
  ev UserPromptSubmit; ago t0 25  # not 29: a slow computer would reach 30
  ev Stop;                      state "25 s: no party" "2 0 0 | 0 0 0"
  ev UserPromptSubmit; ago t0 30
  ev Stop;                      state "30 s: party" "2 0 0 | 0 0 1"
  ev UserPromptSubmit
  ev Interrupt;                 state "Esc ends the turn" "2 0 0 | 0 0 1"
  ev SessionEnd; ev SessionEnd "" s2; state "all sessions closed" "0 0 0 | 0 0 1"
  ev UserPromptSubmit; ago t0 60; ev PostToolUse "$B"
  ev Stop;                      state "tools do not restart the time of the turn" "1 0 0 | 0 0 2"
  touch -d '11 hours ago' "$S/s/s1.json"; "$STICK" publish; state "a session is kept for 12 h" "1 0 0 | 0 0 2"
  touch -d '13 hours ago' "$S/s/s1.json"; "$STICK" publish; state "and then dropped" "0 0 0 | 0 0 2"
}

approvals() {
  reset; ev UserPromptSubmit
  ev PermissionRequest "$B";    state "approval: one alert, still active" "1 1 0 | 1 0 0"
  ev Notification '{"notification_type":"permission_prompt"}'; state "the notification does not alert again" "1 1 0 | 1 0 0"
  ev PostToolUse "$B";          state "approved quickly: heart" "1 1 0 | 1 1 0"
  ev PostToolUse "$B";          state "the next tool has no heart" "1 1 0 | 1 1 0"
  ev PermissionRequest "$B"; ago t 5
  ev PostToolUse "$B";          state "approved after 5 s: no heart" "1 1 0 | 2 1 0"
  ev PermissionRequest "$B"
  ev PostToolUse '{"tool_name":"Read"}'; state "another tool: no heart" "1 1 0 | 3 1 0"
  ev PermissionRequest "$B"
  ev PostToolUseFailure "$B";   state "a tool that failed: no heart" "1 1 0 | 4 1 0"
  ev PermissionRequest "$B"
  ev PostToolUse '{"tool_name":"Bash","agent_id":"a1"}'; state "the same tool in a subagent: no heart" "1 1 0 | 5 1 0"
  ev Stop
  ev PermissionRequest '{"tool_name":"Bash","agent_id":"a1"}'; state "a background subagent alerts, and the session stays idle" "1 0 0 | 6 1 0"
}

questions() {
  reset; ev UserPromptSubmit
  ev PermissionRequest "$Q";    state "a question waits for you" "1 0 1 | 1 0 0"
  ev Notification '{"notification_type":"idle_prompt"}'; state "the idle notice keeps it waiting" "1 0 1 | 1 0 0"
  ev PostToolUse '{"tool_name":"Read","agent_id":"a1"}'; state "a subagent does not end the question" "1 0 1 | 1 0 0"
  ago t 60; ev PostToolUse "$Q"; state "answered" "1 1 0 | 1 0 0"
  ev PermissionRequest "$Q"; ev UserPromptSubmit; state "declined with a new prompt" "1 1 0 | 2 0 0"
  ev PermissionRequest "$Q"; ev Interrupt; state "Esc on a question" "1 0 0 | 3 0 0"
  ev Notification '{"notification_type":"idle_prompt"}'; state "an idle session does not alert" "1 0 0 | 3 0 0"
  ev Notification '{"notification_type":"elicitation_dialog"}'; state "an MCP form waits for you" "1 0 1 | 3 0 0"
  ev UserPromptSubmit; ago t0 60; ev Notification '{"notification_type":"elicitation_dialog"}'
  ev Stop;                      state "a form does not restart the time of the turn" "1 0 0 | 3 0 1"
  ev UserPromptSubmit; ev Stop
  ev PostToolUse '{"tool_name":"Read","agent_id":"a1"}'; state "a background subagent does not wake an idle session" "1 0 0 | 3 0 1"
}

robustness() {
  reset; ev UserPromptSubmit
  local before n out
  before=$(ls "$S/s")
  for n in '' 'not json' '{}' '{"hook_event_name":"Stop","session_id":"../../evil"}'; do
    out=$(printf '%s' "$n" | "$STICK" hook 2>&1; echo "rc=$?"); is "bad input: $n" "rc=0" "$out"
  done
  is "bad input creates no files" "$before" "$(ls "$S/s"; find "$T" -name 'evil*')"
  settle; n=$(wc -l <"$T/args")
  ev PostToolUse "$B"; settle
  is "an ordinary tool does not publish" "$n" "$(wc -l <"$T/args")"
  ev Stop; settle
  is "the end of a turn does" "$((n + 1))" "$(wc -l <"$T/args")"
  # a slow message does not arrive after a newer one
  touch "$T/slow"; ev UserPromptSubmit; while [ -e "$T/slow" ]; do sleep 0.05; done
  ev Stop;                      state "the last message is the newest" "1 0 0 | 0 0 0"
  # sessions in parallel do not lose counts
  reset
  for n in {1..8}; do "$STICK" hook <<<"{\"hook_event_name\":\"PermissionRequest\",\"session_id\":\"p$n\",\"tool_name\":\"Bash\"}" & done; wait
  state "8 sessions at the same time" "8 8 0 | 8 0 0"
  is "messages are retained" "-r -t claude/state -s" "$(grep state "$T/args" | sort -u)"
}

usage_line() {
  local full='{"model":{"display_name":"Opus"},"context_window":{"used_percentage":41.6},"cost":{"total_cost_usd":1.2},"rate_limits":{"five_hour":{"used_percentage":62,"resets_at":111},"seven_day":{"used_percentage":31,"resets_at":222}}}'
  is "statusLine" "Opus | ctx 42% | 5h 62% | 7d 31%" "$("$STICK" status <<<"$full")"
  is "missing limits keep the last values" "Opus | ctx 42% | 5h 62% | 7d 31%" "$(jq -c 'del(.rate_limits)' <<<"$full" | "$STICK" status)"
  settle
  is "published usage" '{"cost":1.2,"ctx":41.6,"d7":31,"h5":62,"model":"Opus","r5":111,"r7":222}' "$(jq -cS . "$T/claude_usage")"
  is "new values replace the old ones" "Opus | ctx 50% | 5h 70% | 7d 31%" \
    "$(jq -c '.context_window.used_percentage = 50 | .rate_limits.five_hour.used_percentage = 70' <<<"$full" | "$STICK" status)"
  # the firmware must read every field that the script publishes, and no other
  local t
  for t in state usage; do
    is "fields of claude/$t in m5stick.yaml" "$(jq -r 'keys[]' "$T/claude_$t")" \
      "$(awk -v t="topic: claude/$t" '/topic: /{on = index($0, t)} /^globals:/{on = 0} on' m5stick.yaml | grep -oP 'x\["\K\w+' | sort)"
  done
}

installer() {
  local s=$HOME/.claude/settings.json out first
  mkdir -p "$HOME/.claude"
  echo '{"model":"opus","hooks":{"Stop":[{"hooks":[{"type":"command","command":"my-own-hook"}]}]}}' >"$s"
  # the first address does not answer, so it asks again
  out=$(printf '192.0.2.9\nwrong\n192.0.2.1\n s3cret pass \n' | "$STICK" install 2>&1)
  is "saves the credentials that work" $'-h 192.0.2.1\n-u claude\n-P  s3cret pass ' "$(cat "$XDG_CONFIG_HOME/mosquitto_pub")"
  is "only you can read them" 600 "$(stat -c %a "$XDG_CONFIG_HOME/mosquitto_pub")"
  is "the password is not shown or passed as an argument" 0 "$(cat "$T/args" - <<<"$out" | grep -c s3cret)"
  is "other settings are kept" "opus my-own-hook" "$(jq -r '"\(.model) \(.hooks.Stop[0].hooks[0].command)"' "$s")"
  is "statusLine is registered" "$STICK status" "$(jq -r .statusLine.command "$s")"
  is "every event is registered" "Interrupt Notification PermissionRequest PostToolUse PostToolUseFailure SessionEnd SessionStart Stop StopFailure UserPromptSubmit" \
    "$(jq -r --arg c "$STICK hook" '[.hooks | to_entries[] | select(any(.value[].hooks[]; .command == $c)) | .key] | sort | join(" ")' "$s")"
  is "no hook can block Claude Code for long" 5 "$(jq -r --arg c "$STICK hook" '[.hooks[][].hooks[] | select(.command == $c) | .timeout] | unique | join(" ")' "$s")"
  is "notifications that are registered" "permission_prompt|idle_prompt|agent_needs_input|elicitation_dialog|elicitation_url_dialog" "$(jq -r '.hooks.Notification[].matcher' "$s")"
  first=$(cat "$s")
  is "installing again does not ask for the password" "Hooks installed in $s (previous copy: $s.bak-stick)" "$("$STICK" install </dev/null 2>&1)"
  is "installing again changes nothing" "$first" "$(cat "$s")"
}

for t in sessions approvals questions robustness usage_line installer; do
  before=$failures; $t
  [ "$failures" = "$before" ] && echo "ok   ${t/_/ }" || echo "FAIL ${t/_/ }"
done
echo "claude-stick.sh: $checks checks, $failures failures"
[ "$failures" = 0 ]
