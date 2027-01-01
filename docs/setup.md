# Setup

Set up the [MQTT broker](broker.md) first. Run every command below from the folder of this repository.

## Claude Code hooks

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

## Firmware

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

## Home Assistant (optional)

To use Home Assistant, add the device through the ESPHome integration.

Everything on the screen works without it. Home Assistant adds brightness control, the battery level and the buttons as entities.
