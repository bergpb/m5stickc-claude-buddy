#!/usr/bin/env bash
# Checks the lists that must match between files: make test
cd "$(dirname "$0")/.." || exit 1
failures=0
same() { # description, expected, got
  if [ "$2" = "$3" ]; then echo "ok   $1"; else failures=1; printf 'FAIL %s\n       expected: %s\n       got:      %s\n' "$1" "$2" "$3"; fi
}
options() { # options of a select entity, in one line
  awk -v n="name: \"$1\"" 'index($0, n) {on = 1} on && /options:/ {list = 1} list {printf "%s", $0} list && /\]/ {exit}' m5stick.yaml | sed 's/.*\[//; s/\].*//' | tr -d ' '
}
[ -s buddy.h ] && [ -s m5stick.yaml ] || exit 1
pets=$(sed -n '/Buddy BUDDIES\[\]/,/^};/s/^  {"\([^"]*\)".*/\1/p' buddy.h | paste -sd,)
sides=$(sed -n 's/.*ORIENTATIONS\[\] = {\(.*\)};/\1/p' buddy.h | tr -d '" ')
same "options of Pet match BUDDIES" "$pets" "$(options Pet)"
same "options of Orientation match ORIENTATIONS" "$sides" "$(options Orientation)"
same "number of pets in the README" "$(tr , '\n' <<<"$pets" | wc -l)" "$(grep -oP 'between the \K\d+(?= pets)' README.md)"
same "the 6 states of each pet are in order" "$(for p in ${pets//,/ }; do echo "$p:012345"; done)" \
  "$(sed -n '/Buddy BUDDIES\[\]/,/^};/s/^  {"\([^"]*\)".*/&/p' buddy.h | sed -E 's/^  \{"(\w+)", [0-9, ]+/\1:/; :a; s/^((\w+):[0-5]*)[{, ]+\2_([0-5])f, \2_\3s, [0-9, ]+\}/\1\3/; ta; s/\}+,$//')"

# the code in m5stick.yaml only runs on the device, so check the lines that are easy to break
block() { awk -v a="$1" -v b="$2" 'index($0, a) {on = 1} on && index($0, b) {exit} on' m5stick.yaml; } # from one text to another
has() { same "$1" "$2" "$(grep -oF -- "$2" <<<"$3" | head -1)"; }
same "order of the arguments of on_state" "total run wait ts ask heart done" "$(block 'topic: claude/state' 'topic: claude/usage' | grep -oP 'x\["\K\w+' | paste -sd' ')"
same "each usage value goes to its own field" "" "$(block 'topic: claude/usage' 'globals:' | grep 'x\["' | grep -vP 'stick\.(\w+) = x\["\1"\]')"
has "button B saves the pet" "id(saved_pet) = stick.pet;" "$(block 'name: "Button B"' 'output:')"
has "Home Assistant saves the pet" "set_pet(id(saved_pet) = buddy_index(" "$(block 'name: "Pet"' 'switch:')"
has "Home Assistant saves the orientation" "id(saved_orientation) = orientation_index(" "$(block 'name: "Orientation"' 'id: pet_select')"
has "Home Assistant changes the orientation" "stick.orient(id(saved_orientation));" "$(block 'name: "Orientation"' 'id: pet_select')"
has "the device knows when the broker is gone" "stick.online = id(broker).is_connected();" "$(block 'interval: 200ms' 'stick.step(')"
# ESPHome ignores an option with a wrong name, without any warning
keys() { sed -n '/^substitutions:/,/^$/p' "$1" | grep -oP '^  (# )?\K\w+(?=: )' | sort; }
same "options in local.yaml.example exist in m5stick.yaml" "" "$(comm -23 <(keys local.yaml.example) <(keys m5stick.yaml))"
for v in clock_after off_after; do
  ms=$(sed -n "s/^  $v: \"\([0-9]*\)\".*/\1/p" m5stick.yaml)
  same "$v: $ms is in milliseconds" yes "$([ "${ms:-0}" -ge 1000 ] && echo yes)"
done
for v in pet:"$pets" orientation:"$sides"; do
  value=$(sed -n "s/^  ${v%%:*}: *\([a-z_]*\).*/\1/p" m5stick.yaml | head -1)
  same "${v%%:*}: $value is a valid option" "$value" "$(tr , '\n' <<<"${v#*:}" | grep -Fx -- "$value")"
done
exit $failures
