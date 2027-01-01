# Setup

Set up the [MQTT broker](broker.md) first. Run every command below from the folder of this repository.

## Editing files with vim

Some steps ask you to edit a file with `vim`:

1. Open the file with the command shown, such as `vim secrets.yaml`.
2. Press `i` to start typing, and make your changes. Move with the arrow keys.
3. Press `Esc`, type `:wq` and press `Enter` to save and exit. To exit without saving, type `:q!` instead.

## Claude Code hooks

Hooks are commands that Claude Code runs on its own. Here they send its status to the broker.

If you ran `make broker-secret`, `~/.config/mosquitto_pub` is ready. Check that its `-h` line has your broker address. Otherwise, create the file with `vim ~/.config/mosquitto_pub` and type these three lines, replacing the words in capitals:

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

To check that messages arrive, run this command and leave it open:

```bash
mosquitto_sub -h BROKER_IP -u stick -P STICK_PASSWORD -t 'claude/#' -v
```

`STICK_PASSWORD` is the password you chose for the `stick` user. If you ran `make broker-secret`, it is the `mqtt_password` value in `secrets.yaml`.

Then open a new Claude Code session in another terminal and send a message. **It works if a line starting with `claude/state` appears.** If you see `not authorised`, the password is wrong. Press `Ctrl+C` to stop the command.

## Firmware

The firmware is the program that runs on the M5StickC. Install ESPHome, the tool that builds it:

```bash
pipx install esphome
pipx ensurepath
```

Close the terminal, open a new one and go back to the project folder. If the installation fails, see [Troubleshooting](troubleshooting.md).

Create your settings file and open it:

```bash
cp -n secrets.yaml.example secrets.yaml    # -n keeps the file if it already exists
vim secrets.yaml
```

Fill in these values and keep the quotes:

| Setting | Value |
|---|---|
| `wifi_ssid` | Name of your Wi-Fi network. It must be a 2.4 GHz network |
| `wifi_password` | Password of your Wi-Fi network |
| `mqtt_broker` | The `BROKER_IP` of the previous steps. A name also works if the M5StickC can resolve it |
| `mqtt_password` | The password of the `stick` user. Already filled in if you ran `make broker-secret` |

The clock uses the time zone of Fortaleza, Brazil. To change it, run `vim m5stick.yaml` and edit `timezone` at the top. See [Configuration](configuration.md).

Connect the M5StickC to the computer with the USB cable and find its port:

```bash
ls /dev/ttyUSB*
```

Flash it, which means copying the firmware to the device. Use the port from the last command:

```bash
make deploy DEVICE=/dev/ttyUSB0
```

The first time takes several minutes. If you see `Permission denied`, run `sudo usermod -aG dialout $USER`, restart the computer and try again.

**It works if the pet wakes up when you send a message to Claude Code.** If it does not, see [Troubleshooting](troubleshooting.md).

Later updates can go over Wi-Fi:

```bash
make deploy                     # uses m5stick-claude.local
make deploy DEVICE=DEVICE_IP    # if that name does not resolve
```

`DEVICE_IP` is the address of the M5StickC, shown in the list of connected devices of your router.

`make deploy` checks the files, compiles, uploads and then shows the logs. Press `Ctrl+C` to leave them. `make build` compiles without uploading, and `make logs` shows the logs again.

## Home Assistant (optional)

To use Home Assistant, add the device through the ESPHome integration.

Everything on the screen works without it. Home Assistant adds brightness control, the battery level and the buttons as entities.
