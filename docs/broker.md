# MQTT broker

The broker is a program that passes messages from your computer to the M5StickC. Run every command below from the folder of this repository.

Choose one. If you are not sure, use [Without Kubernetes](#without-kubernetes).

- [With Kubernetes](#with-kubernetes), for experienced users who already have a cluster.
- [Without Kubernetes](#without-kubernetes), to run Mosquitto directly on a Linux computer.
- **A broker you already have**, such as a Mosquitto container or the Home Assistant add-on. Create the users `claude` and `stick` with the permissions in the `/etc/mosquitto/acl` part of [Without Kubernetes](#without-kubernetes), then go to [Claude Code hooks](setup.md#claude-code-hooks).

## With Kubernetes

You need `kubectl`, `openssl`, MetalLB and the `local-path` storage class that comes with k3s.

Open the Service file and set `metallb.io/loadBalancerIPs` to a free address in your MetalLB pool ([how to use vim](setup.md#editing-files-with-vim)):

```bash
vim kubernetes/service.yaml
```

That address is the `BROKER_IP` in the next steps. Then create the passwords:

```bash
make broker-secret
```

This generates a random password for each user and saves them in three places:

| Where | What |
|---|---|
| Kubernetes Secret `mosquitto-auth` | Both users, hashed |
| `~/.config/mosquitto_pub` | User `claude`, used by this computer. A new file also gets the broker address |
| `secrets.yaml` | User `stick`, used by the M5StickC. Also keeps the `claude` password as `mqtt_claude_password`, so you can look up both later |

If the Secret already exists, nothing changes.

Optionally, review what will be created:

```bash
make broker-diff
```

Start the broker:

```bash
make broker-apply
```

Check that it works. The pod must be `1/1 Running`, and `EXTERNAL-IP` must not be `<pending>`:

```bash
kubectl -n mqtt get pods
kubectl -n mqtt get svc mosquitto
```

### Replacing the passwords

Create new passwords, then update the M5StickC, because it cannot connect until it has the new one:

```bash
make broker-secret ROTATE=1
make deploy
```

## Without Kubernetes

Use a Linux computer that stays on. It can be the one where you use Claude Code. If it is another one, run every command of this section on that computer, and install Mosquitto there first: the package is `mosquitto` on Fedora, Debian and Ubuntu.

Find the IP address of that computer, which is its address on your network:

```bash
hostname -I
```

It is usually the first one, such as `192.168.1.20`. Write it down: it replaces `BROKER_IP` in the next steps. The address must not change, so reserve it for this computer in the settings of your router.

Create two users, one command at a time. `sudo` may ask for the password of your computer. Then each command asks you to choose a password for that user. Use only letters and numbers, and write both down. Nothing shows on the screen while you type a password.

The user `claude`, for the computer running Claude Code. The `-c` creates a new file and erases any users already in it:

```bash
sudo mosquitto_passwd -c /etc/mosquitto/passwd claude
```

The user `stick`, for the M5StickC:

```bash
sudo mosquitto_passwd /etc/mosquitto/passwd stick
```

Set what each user can do, and replace the Mosquitto configuration (if there is one already, it is kept as `mosquitto.conf.bak`). Copy the whole block at once, including the `EOF` lines:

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

sudo install -d -o mosquitto -g mosquitto /var/lib/mosquitto
sudo chown mosquitto:mosquitto /etc/mosquitto/passwd /etc/mosquitto/acl
sudo chmod 640 /etc/mosquitto/passwd /etc/mosquitto/acl
```

Start the broker:

```bash
sudo systemctl enable mosquitto
sudo systemctl restart mosquitto
```

Check that it is running. The answer must be `active`:

```bash
systemctl is-active mosquitto
```

If the computer has a firewall, open port 1883 for your local network. On Fedora:

```bash
sudo firewall-cmd --permanent --add-port=1883/tcp
sudo firewall-cmd --reload
```

On Ubuntu:

```bash
sudo ufw allow 1883/tcp
```

Next: [Claude Code hooks](setup.md#claude-code-hooks).

### Changing a password

To change the password of the `claude` user, run this on the computer with the broker:

```bash
sudo mosquitto_passwd /etc/mosquitto/passwd claude
sudo systemctl restart mosquitto
```

Then, on the computer running Claude Code, delete the saved password and type the new one when asked:

```bash
rm ~/.config/mosquitto_pub
make hooks
```

To change the password of the `stick` user, run this on the computer with the broker:

```bash
sudo mosquitto_passwd /etc/mosquitto/passwd stick
sudo systemctl restart mosquitto
```

Then change `mqtt_password` in `secrets.yaml` and update the M5StickC:

```bash
vim secrets.yaml
make deploy
```

`mosquitto_passwd` may warn that the owner of the file is not root. The password is changed anyway.
