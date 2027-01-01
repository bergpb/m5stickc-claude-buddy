# MQTT broker

Run every command below from the folder of this repository.

Choose one:

- [With Kubernetes](#with-kubernetes), if you have a cluster.
- [Without Kubernetes](#without-kubernetes), to run Mosquitto directly on a Linux computer.
- **A broker you already have**, such as a Mosquitto container or the Home Assistant add-on. Create the users `claude` and `stick` with the permissions listed in the `acl` section of `kubernetes/configmap.yaml`, then go to [Claude Code hooks](setup.md#claude-code-hooks).

## With Kubernetes

You need `kubectl`, `openssl`, MetalLB and the `local-path` storage class that comes with k3s.

Set `metallb.io/loadBalancerIPs` in `kubernetes/service.yaml` to a free address in your MetalLB pool. Then create the passwords:

```bash
make broker-secret
```

This generates a random password for each user and saves them in three places:

| Where | What |
|---|---|
| Kubernetes Secret `mosquitto-auth` | Both users, hashed |
| `~/.config/mosquitto_pub` | User `claude`, used by this computer. A new file also gets the broker address |
| `secrets.yaml` | User `stick`, used by the M5StickC. Also keeps the `claude` password as `mqtt_claude_password`, so you can look up both later |

If the Secret already exists, nothing changes. To replace the passwords, run `make broker-secret ROTATE=1` and then `make deploy`, because the M5StickC cannot connect until it has the new one.

Now start the broker:

```bash
make broker-diff     # optional: review the changes first
make broker-apply
kubectl -n mqtt get pods             # must be 1/1 Running
kubectl -n mqtt get svc mosquitto    # EXTERNAL-IP must not be <pending>
```

## Without Kubernetes

Use a Linux computer that stays on and always has the same IP address. That address is the `BROKER_IP` in the next steps. On Debian and Ubuntu, install the packages `mosquitto` and `mosquitto-clients`.

Create the two users. Each command asks you to choose a password:

```bash
sudo mosquitto_passwd -c /etc/mosquitto/passwd claude    # used by the computer running Claude Code
sudo mosquitto_passwd /etc/mosquitto/passwd stick        # used by the M5StickC
```

Set what each user can do, and replace the Mosquitto configuration (if there is one already, it is kept as `mosquitto.conf.bak`):

```bash
sudo tee /etc/mosquitto/acl >/dev/null <<'EOF'
user claude
topic write claude/#

user stick
topic read claude/#
topic readwrite m5stick-claude/#
EOF

sudo test ! -f /etc/mosquitto/mosquitto.conf || sudo cp -n /etc/mosquitto/mosquitto.conf /etc/mosquitto/mosquitto.conf.bak
sudo tee /etc/mosquitto/mosquitto.conf >/dev/null <<'EOF'
listener 1883
allow_anonymous false
password_file /etc/mosquitto/passwd
acl_file /etc/mosquitto/acl
persistence true
persistence_location /var/lib/mosquitto/
EOF

sudo install -d -o mosquitto -g mosquitto /var/lib/mosquitto    # keeps the last state across restarts
sudo chown mosquitto:mosquitto /etc/mosquitto/passwd /etc/mosquitto/acl
sudo chmod 640 /etc/mosquitto/passwd /etc/mosquitto/acl
```

Start the broker:

```bash
sudo systemctl enable mosquitto
sudo systemctl restart mosquitto
systemctl status mosquitto    # must be active (running)
```

If the computer has a firewall, open port 1883 for your local network. On Fedora:

```bash
sudo firewall-cmd --permanent --add-port=1883/tcp
sudo firewall-cmd --reload
```

Next: [Claude Code hooks](setup.md#claude-code-hooks).
