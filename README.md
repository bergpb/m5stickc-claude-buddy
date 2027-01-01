# M5StickC Claude Buddy

A desk companion for [Claude Code](https://code.claude.com/docs) running on the **original M5StickC** (80×160 screen). An ASCII pet shows what Claude is doing, and it alerts you when an approval is needed.

![Demo](docs/images/demo.gif)

It is built with ESPHome and MQTT, so it works with Claude Code in the terminal on Linux and integrates with Home Assistant. The device is **read-only**: it tells you about requests, and you answer them in Claude Code.

> Unofficial project, not affiliated with Anthropic.

## How it works

```mermaid
flowchart LR
    A[Claude Code<br>hooks + statusLine] -->|claude-stick.sh| B[(Mosquitto<br>MQTT broker)]
    B -->|MQTT| C[M5StickC<br>ESPHome]
    C <-->|native API| D[Home Assistant<br>brightness, battery]
```

| File | Purpose |
|---|---|
| `m5stick.yaml` | ESPHome firmware configuration |
| `buddy.h` | Pets, pages, buttons and drawing code |
| `claude-stick.sh` | Publishes Claude Code state to MQTT |
| `kubernetes/` | MQTT broker for k3s with MetalLB, applied with kustomize |
| `broker-secret.sh` | Generates the MQTT passwords (`make broker-secret`) |
| `secrets.yaml.example` | Template for `secrets.yaml` |
| `Makefile` | Check, build and deploy commands. Run `make` to list them |

## Using it

### Controls

![Controls](docs/images/controls.png)

### Pages

![Pages](docs/images/pages.png)

Press A to go to the next page. Pages also change on their own:

| When | What happens |
|---|---|
| An approval is requested | Goes back to page 1 |
| 1 min with no session and no button press | Opens the clock |
| A session starts while the clock is showing | Goes back to page 1 |
| 30 min with no session and no button press | Turns the screen off |

You can hide the clock page or keep the screen always on. See [Configuration](#configuration).

When Claude asks for an approval, the red LED blinks 3 times and the pet shows "Needs you" for 6 seconds. The alert does not stay on, because Claude Code does not report when you approve.

When Claude is waiting for your next message, the LED keeps blinking until you answer.

Usage numbers turn yellow at 75% and red at 90%. The context bar turns yellow at 70% and red at 85%.

### Pet states

![Pet states](docs/images/states.png)

For the hearts, the 5 seconds count from the request, so they include the time you take to approve it.

### Pets

![Pets](docs/images/pets.png)

Press B to switch between the 18 pets. The device remembers the one you choose.

## Requirements

- Original M5StickC (not Plus or Plus2) and a USB-A to USB-C cable
- 2.4 GHz Wi-Fi
- An MQTT broker. [Step 2](#2-mqtt-broker) sets one up with or without Kubernetes
- Internet access for the M5StickC, because the clock is set from public NTP servers
- Optional: Home Assistant, for brightness control. See [step 5](#5-home-assistant-optional)
- On the computer running Claude Code: `bash`, `make`, `jq`, `flock` and `mosquitto_pub`
- Claude Code 2.1.335 or later, for the `Interrupt` hook
- ESPHome. Tested with 2026.12.3

The 5-hour and 7-day numbers need a Claude Pro or Max plan. They appear after the first response of a session.

## Setup


### 1. Requirements

Clone or download this repository, and run every command below from its folder.

```bash
sudo dnf install make mosquitto jq pipx # on Fedora
```

### 2. MQTT broker

Choose one:

- [With Kubernetes](#with-kubernetes), if you have a cluster.
- [Without Kubernetes](#without-kubernetes), to run Mosquitto directly on a Linux computer.
- **A broker you already have**, such as a Mosquitto container or the Home Assistant add-on. Create the users `claude` and `stick` with the permissions listed in the `acl` section of `kubernetes/configmap.yaml`, then go to step 3.

#### With Kubernetes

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

#### Without Kubernetes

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

### 3. Claude Code hooks

If you ran `make broker-secret`, `~/.config/mosquitto_pub` is ready. Check that its `-h` line has your broker address. Otherwise, create the file with one option per line:

```
-h BROKER_IP
-u claude
-P PASSWORD_OF_THE_CLAUDE_USER
```

Then install the hooks:

```bash
chmod 600 ~/.config/mosquitto_pub
make hooks
```

`make hooks` copies `claude-stick.sh` to `~/.claude/`, backs up `~/.claude/settings.json`, keeps your other hooks and **replaces your current `statusLine`**. If you change the script later, `make script` updates only the copy.

The backup is `~/.claude/settings.json.bak-stick`. Running `make hooks` again overwrites it, so copy it somewhere else first if you want to keep your original settings.

Open a new Claude Code session and check that messages arrive:

```bash
mosquitto_sub -h BROKER_IP -u stick -P STICK_PASSWORD -t 'claude/#' -v
```

`STICK_PASSWORD` is the `mqtt_password` value in `secrets.yaml`.

### 4. Firmware

```bash
pipx install esphome
cp -n secrets.yaml.example secrets.yaml    # -n keeps the file if it already exists
```

Set `wifi_ssid`, `wifi_password` and `mqtt_broker` in `secrets.yaml`. `mqtt_broker` is the name or IP address of your broker, and the M5StickC must be able to resolve the name. If you did not run `make broker-secret`, also set `mqtt_user` to `stick` and `mqtt_password` to the password of that user.

Flash over USB the first time:

```bash
make deploy DEVICE=/dev/ttyUSB0
```

Later updates can go over Wi-Fi:

```bash
make deploy                     # uses m5stick-claude.local
make deploy DEVICE=DEVICE_IP    # if that name does not resolve
```

`make deploy` checks the files, compiles, uploads and then shows the logs. Press `Ctrl+C` to leave them. `make build` compiles without uploading, and `make logs` shows the logs again.

### 5. Home Assistant (optional)

To use Home Assistant, add the device through the ESPHome integration.

Everything on the screen works without it. Home Assistant adds brightness control, the battery level and the buttons as entities.

## Configuration

At the top of `m5stick.yaml` (run `make deploy` after changing them):

| Substitution | Default | Meaning |
|---|---|---|
| `pet` | `cat` | Pet used on the first boot |
| `clock_after` | `60000` | Milliseconds with no session before the clock |
| `off_after` | `1800000` | Milliseconds with no session before the screen turns off |
| `show_clock` | `"true"` | `"false"` removes the clock page. With no session, the sleeping pet shows instead |
| `keep_screen_on` | `"false"` | `"true"` never turns the screen off, and `off_after` is ignored |
| `timezone` | `America/Fortaleza` | Time zone of the clock, as a [TZ database name](https://en.wikipedia.org/wiki/List_of_tz_database_time_zones) |

Environment variables read by `claude-stick.sh`:

| Variable | Default | Meaning |
|---|---|---|
| `CLAUDE_STICK_TOPIC` | `claude` | MQTT topic prefix. Also change it in `m5stick.yaml` and in the broker ACL |

Home Assistant entities: `Brightness`, `Screen`, `Battery`, `Chip temperature` (well above room temperature), `Button A` and `Button B`.

## Security

- The broker has no TLS, so messages travel in plain text. They contain session counts, usage, cost and the model name, but no commands. Keep port 1883 inside your network.
- The `claude` user can only publish, to `claude/#`. The `stick` user can read `claude/#`, and read and write its own `m5stick-claude/#`.
- Over-the-air updates have no password by default. Add `password:` under `- platform: esphome` in `ota:` to require one.
- The API that Home Assistant uses is not encrypted, so other devices on your network can connect to the M5StickC. To require a key, create one with `openssl rand -base64 32`, save it in `secrets.yaml` as `api_encryption_key`, and add the `encryption` lines below under `api:` in `m5stick.yaml`. Home Assistant then asks for the key.

  ```yaml
  api:
    reboot_timeout: 0s
    encryption:
      key: !secret api_encryption_key
  ```

## Troubleshooting

| Problem | Try this |
|---|---|
| ESPHome fails to install on a very new Python | `pipx install --python python3.13 esphome` |
| `Permission denied` on `/dev/ttyUSB0` | Add your user to the `dialout` group and log in again |
| Device does not power on or show up over USB | Use a USB-A to USB-C cable that carries data |
| `Lookup error` from `mosquitto_pub` | The broker name does not resolve. Use its IP address |
| Clock stays at `--:--` | The M5StickC cannot reach the NTP servers. Allow UDP port 123, or set `servers` under `time` in `m5stick.yaml` |
| Usage stays at 0 | Wait for the first response, then check the `claude/usage` topic |
| Pet never wakes up | Check the `claude/state` topic and open a new Claude Code session |
| Wrong colors or shifted image | Check `color_order`, `invert_colors` and `dimensions` against this repository |

If the case is opening or bulging, do not charge the device. The battery may be swollen.

## Credits

- Pet artwork and animations: [anthropics/claude-desktop-buddy](https://github.com/anthropics/claude-desktop-buddy), MIT
- 5×7 font: [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library), BSD 2-Clause
- Power management: [realholgi/esphome-axp192](https://github.com/realholgi/esphome-axp192), downloaded at build time

The MIT and BSD notices are at the top of `buddy.h` and must stay there.

## License

[MIT](LICENSE). The bundled pet artwork and font keep their own licenses, listed in [Credits](#credits).
