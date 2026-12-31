#!/usr/bin/env bash
# Generates random MQTT passwords and saves them everywhere they are needed:
#   Kubernetes Secret mosquitto-auth   both users, hashed
#   ~/.config/mosquitto_pub            user claude (this computer)
#   secrets.yaml                       user stick (the M5StickC), plus a copy of the claude password
# Stops if the Secret already exists. With --rotate, replaces the passwords.
set -euo pipefail
umask 077
cd "$(dirname "$(readlink -f "$0")")"
PUB=$HOME/.config/mosquitto_pub

echo "Cluster: $(kubectl config current-context)"
exists=$(kubectl get secret mosquitto-auth -n mqtt --ignore-not-found -o name)
if [ -n "$exists" ] && [ "${1:-}" != --rotate ]; then
  echo "The Secret mosquitto-auth already exists. Nothing changed."
  echo "To replace the passwords: make broker-secret ROTATE=1 (then run make deploy to update the M5StickC)"
  exit 0
fi

tmp=$(mktemp -d); trap 'rm -rf "$tmp"' EXIT
claude=$(openssl rand -hex 24)
stick=$(openssl rand -hex 24)

# hash through a file, so the passwords never appear on a command line
printf 'claude:%s\nstick:%s\n' "$claude" "$stick" >"$tmp/passwd"
mosquitto_passwd -U "$tmp/passwd"

# prepare both local files first, keeping every other line
if [ -s "$PUB" ]; then grep -vE '^(-u|-P|--username|--pw)( |$)' "$PUB" >"$tmp/pub" || true
else sed -n 's/.*loadBalancerIPs: *\([^ ]*\).*/-h \1/p' kubernetes/service.yaml >"$tmp/pub"; fi
printf -- '-u claude\n-P %s\n' "$claude" >>"$tmp/pub"

[ -s secrets.yaml ] && src=secrets.yaml || src=secrets.yaml.example
grep -vE '^mqtt_(user|password|claude_password):' "$src" >"$tmp/secrets" || true
printf 'mqtt_user: "stick"\nmqtt_password: "%s"\n' "$stick" >>"$tmp/secrets"
printf 'mqtt_claude_password: "%s"  # for reference, not used by the firmware\n' "$claude" >>"$tmp/secrets"

kubectl apply -f kubernetes/namespace.yaml
kubectl create secret generic mosquitto-auth -n mqtt --from-file=passwd="$tmp/passwd" --dry-run=client -o yaml |
  kubectl apply --server-side --force-conflicts -f -
mkdir -p "$(dirname "$PUB")"
mv "$tmp/pub" "$PUB"
mv "$tmp/secrets" secrets.yaml
echo "Updated $PUB and secrets.yaml"

# Mosquitto only reads the passwords when the pod starts
if [ -n "$(kubectl get deployment mosquitto -n mqtt --ignore-not-found -o name)" ]; then
  kubectl rollout restart deployment mosquitto -n mqtt
fi
if [ "$src" = secrets.yaml.example ]; then echo "Next: set wifi_ssid, wifi_password and mqtt_broker in secrets.yaml"; fi
if [ -n "$exists" ]; then echo "Next: run make deploy. The M5StickC cannot connect until it has the new password"; fi
