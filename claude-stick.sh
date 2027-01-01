#!/usr/bin/env bash
# Publishes Claude Code state to MQTT for the M5StickC.
#   claude-stick.sh hook     called by the hooks (JSON on stdin)
#   claude-stick.sh status   called by the statusLine
#   claude-stick.sh install  registers the hooks in ~/.claude/settings.json
# Broker, user and password go in ~/.config/mosquitto_pub (one option per line). install asks for them if it is missing.
umask 077
PREFIX=${CLAUDE_STICK_TOPIC:-claude}
DIR=${XDG_RUNTIME_DIR:-/tmp/claude-stick-$UID}/claude-stick
SELF=$(readlink -f "$0")

pub() { timeout 3 mosquitto_pub -r -t "$PREFIX/$1" -s; }

# Always publishes the current snapshot: even out of order, the last message is the right one.
publish_state() {
  exec 8>"$DIR/pub.lock"; flock -w 5 8 || return
  exec 9>"$DIR/lock"; flock -w 5 9 || return
  find "$DIR/s" -name '*.json' -mmin +720 -delete 2>/dev/null
  local c; c=$(cat "$DIR/count.json" 2>/dev/null); [ -n "$c" ] || c='{}'
  local out; out=$(cat "$DIR"/s/*.json 2>/dev/null | jq -sc --argjson c "$c" '
    {total: length, run: map(select(.s == "run")) | length, wait: map(select(.s == "wait")) | length,
     ask: ($c.ask // 0), heart: ($c.heart // 0), done: ($c.done // 0), ts: (now | floor)}')
  flock -u 9
  printf '%s' "$out" | pub state
}

hook() {
  local in ev sid f old new
  in=$(cat)
  IFS=$'\t' read -r ev sid < <(jq -r '[.hook_event_name, .session_id] | @tsv' <<<"$in")
  [[ $sid =~ ^[A-Za-z0-9_-]+$ ]] || return 0
  mkdir -p "$DIR/s"; f=$DIR/s/$sid.json
  exec 9>"$DIR/lock"; flock -w 2 9 || return 0
  old=$(cat "$f" 2>/dev/null); [ -n "$old" ] || old='{"s":"none"}'
  if [ "$ev" = SessionEnd ]; then rm -f "$f"; else
    new=$(jq -c --argjson o "$old" '
      def idle: {s: "idle"};
      def busy: idle + {s: "run", t0: ($o.t0 // (now | floor))};
      (now | floor) as $now | (.agent_id // "") as $ag |
      if .hook_event_name == "SessionStart" then (if $o.s == "none" then idle else $o end)
      elif .hook_event_name == "UserPromptSubmit" then busy + {t0: $now}
      elif .hook_event_name == "PermissionRequest" then
        # no hook tells when you approve, so this is a one-time alert and the session stays active
        (if $o.s == "idle" and $ag != "" then $o else busy end) + {ask: true, t: $now, tool: .tool_name, ag: $ag}
        # a question ends when you answer it, so the alert can stay on until then
        + (if .tool_name == "AskUserQuestion" then {s: "wait"} else {} end)
      elif .hook_event_name == "Notification" then
        # PermissionRequest already alerted, and an idle session does not need you
        if .notification_type == "permission_prompt" or .notification_type == "idle_prompt" then $o
        else {s: "wait", t0: ($o.t0 // $now)} end
      elif (.hook_event_name | startswith("PostToolUse")) then
        if $ag != "" and ($o.s == "idle" or $o.s == "wait") then $o
        else busy + {heart: (.hook_event_name == "PostToolUse" and $o.tool == .tool_name and $o.ag == $ag and $now - $o.t < 5)} end
      elif .hook_event_name == "Stop" then idle + {done: ($o.t0 != null and $now - $o.t0 >= 30)}
      else idle end' <<<"$in") || return 0
    # ask/heart/done are counters: the Stick animates when the number changes
    if [[ $new == *'"ask":true'* || $new == *'"heart":true'* || $new == *'"done":true'* ]]; then
      local c; c=$(cat "$DIR/count.json" 2>/dev/null); [ -n "$c" ] || c='{}'
      jq -c --argjson n "$new" '.ask = (.ask // 0) + (if $n.ask then 1 else 0 end) | .heart = (.heart // 0) + (if $n.heart then 1 else 0 end) | .done = (.done // 0) + (if $n.done then 1 else 0 end)' \
        <<<"$c" >"$DIR/count.tmp" && mv "$DIR/count.tmp" "$DIR/count.json"
    fi
    printf '%s' "$new" | jq -c 'del(.ask, .heart, .done)' >"$f"
    # after an ordinary tool nothing changes on screen: do not publish
    [[ $ev == PostToolUse* && $old == *'"s":"run"'* && $new != *'"heart":true'* ]] && return 0
  fi
  flock -u 9; exec 9>&-
  setsid "$SELF" publish </dev/null >/dev/null 2>&1 &
}

status() {
  local in u; in=$(cat); mkdir -p "$DIR"
  exec 9>"$DIR/usage.lock"; flock -w 1 9
  u=$(cat "$DIR/usage.json" 2>/dev/null); [ -n "$u" ] || u='{}'
  u=$(jq -c --argjson u "$u" '$u + ({h5: .rate_limits.five_hour.used_percentage, r5: .rate_limits.five_hour.resets_at,
      d7: .rate_limits.seven_day.used_percentage, r7: .rate_limits.seven_day.resets_at,
      ctx: (.context_window.used_percentage // 0), cost: (.cost.total_cost_usd // 0), model: .model.display_name}
      | with_entries(select(.value != null)))' <<<"$in") || return 0
  printf '%s' "$u" >"$DIR/usage.tmp" && mv "$DIR/usage.tmp" "$DIR/usage.json"
  flock -u 9; exec 9>&-
  setsid "$SELF" publish-usage </dev/null >/dev/null 2>&1 &
  jq -r 'def p: if . == null then "-" else "\(round)%" end; "\(.model) | ctx \(.ctx | p) | 5h \(.h5 | p) | 7d \(.d7 | p)"' <<<"$u"
}

# Without a credentials file: asks for the broker address and password, tests them and saves them.
credentials() {
  local f=${XDG_CONFIG_HOME:-$HOME/.config}/mosquitto_pub host pass
  [ -s "$f" ] && return
  tmp=$(mktemp -d) || return; trap 'rm -rf "$tmp"' EXIT
  while :; do
    read -rp "Broker address, such as 192.168.1.20: " host || return
    IFS= read -rsp "Password of the claude user (it does not show while you type): " pass || return
    echo; echo "Connecting to the broker..."
    # through a file, so the password never appears on a command line
    printf -- '-h %s\n-u claude\n-P %s\n' "$host" "$pass" >"$tmp/mosquitto_pub"
    XDG_CONFIG_HOME=$tmp timeout 5 mosquitto_pub -t "$PREFIX/test" -n && break
    printf 'Could not connect. Check the address and the password, then try again (Ctrl+C to stop).\n\n'
  done
  mkdir -p "$(dirname "$f")" && mv "$tmp/mosquitto_pub" "$f" && echo "Connected. Saved in $f"
}

install() {
  local s=${CLAUDE_CONFIG_DIR:-$HOME/.claude}/settings.json cmd; cmd=$(printf %q "$SELF")
  mkdir -p "$(dirname "$s")"; [ -s "$s" ] || echo '{}' >"$s"
  cp "$s" "$s.bak-stick"
  jq --arg c "$cmd" '
    def mine: ((.command // "") | (contains("claude-stick.sh") or contains("claude/wait")));
    def h($m): (if $m == "" then {} else {matcher: $m} end) + {hooks: [{type: "command", command: ($c + " hook"), timeout: 5}]};
    .hooks = ((.hooks // {}) | map_values(map(.hooks |= map(select(mine | not))) | map(select(.hooks | length > 0))))
    | reduce ("SessionStart", "SessionEnd", "UserPromptSubmit", "PermissionRequest", "PostToolUse", "PostToolUseFailure", "Stop", "StopFailure", "Interrupt") as $e (.; .hooks[$e] += [h("")])
    | .hooks.Notification += [h("permission_prompt|idle_prompt|agent_needs_input|elicitation_dialog|elicitation_url_dialog")]
    | .statusLine = {type: "command", command: ($c + " status")}' "$s.bak-stick" >"$s.tmp" && mv "$s.tmp" "$s" &&
    echo "Hooks installed in $s (previous copy: $s.bak-stick)"
}

case ${1:-} in
  hook) hook >/dev/null 2>&1; exit 0 ;;
  status) status ;;
  publish) publish_state ;;
  publish-usage) exec 8>"$DIR/pubu.lock"; flock -w 5 8 && pub usage <"$DIR/usage.json" ;;
  install) credentials && install ;;
  *) sed -n '2,6p' "$0" ;;
esac

