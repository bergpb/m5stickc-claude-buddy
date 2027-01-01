# Setup

Set up the [MQTT broker](broker.md) first. Run every command below from the folder of this repository.

## Editing files with vim

Some steps ask you to edit a file with `vim`:

1. Open the file with the command shown, such as `vim secrets.yaml`.
2. Press `i` to start typing, and make your changes. Move with the arrow keys.
3. Press `Esc`, type `:wq` and press `Enter` to save and exit. To exit without saving, type `:q!` instead.

## Claude Code hooks

Hooks are commands that Claude Code runs on its own. Here they send its status to the broker.

Install them:

```bash
make hooks
```

The first time, it asks for two things:

| Question | Answer |
|---|---|
| Broker address | The `BROKER_IP` of the previous steps |
| Password of the `claude` user | The password you chose for the `claude` user. Nothing shows while you type it |

It then tests the connection. If the address or the password is wrong, it asks again. If you ran `make broker-secret`, both are already saved and it does not ask.

`make hooks` copies `claude-stick.sh` to `~/.claude/`, backs up `~/.claude/settings.json`, keeps your other hooks and **replaces your current `statusLine`**. If you change the script later, `make script` updates only the copy.

The backup is `~/.claude/settings.json.bak-stick`. Running `make hooks` again overwrites it. To keep your original settings, make a copy right after the first `make hooks`:

```bash
cp ~/.claude/settings.json.bak-stick ~/.claude/settings.json.original
```

To remove the hooks and get your old `statusLine` back, restore that copy. Any change you made to the settings after installing the hooks is lost:

```bash
cp ~/.claude/settings.json.original ~/.claude/settings.json
```

The address and the password are saved in `~/.config/mosquitto_pub`. To change them later, delete the file and run `make hooks` again:

```bash
rm ~/.config/mosquitto_pub
make hooks
```

### Check that messages arrive

Replace the words in capitals, run this command and leave it open:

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

Create your settings file and open it. If the file already exists, it is kept:

```bash
cp -n secrets.yaml.example secrets.yaml
vim secrets.yaml
```

Fill in these values and keep the quotes:

| Setting | Value |
|---|---|
| `wifi_ssid` | Name of your Wi-Fi network. It must be a 2.4 GHz network |
| `wifi_password` | Password of your Wi-Fi network |
| `mqtt_broker` | The `BROKER_IP` of the previous steps. A name also works if the M5StickC can resolve it |
| `mqtt_password` | The password of the `stick` user. Already filled in if you ran `make broker-secret` |

The clock uses the time zone of Fortaleza, Brazil. To change it, create this file and set `timezone` in it. See [Configuration](configuration.md) for the other options.

```bash
cp -n local.yaml.example local.yaml
vim local.yaml
```

Connect the M5StickC to the computer with the USB cable and find its port:

```bash
ls /dev/ttyUSB*
```

Flash it, which means copying the firmware to the device. Use the port from the last command:

```bash
make deploy DEVICE=/dev/ttyUSB0
```

The first time takes several minutes. The command ends by showing the logs. Press `Ctrl+C` to leave them.

If you see `Permission denied`, run this command, restart the computer and try again:

```bash
sudo usermod -aG dialout $USER
```

**It works if the pet wakes up when you send a message to Claude Code.** If it does not, see [Troubleshooting](troubleshooting.md).

Later updates can go over Wi-Fi, without the cable:

```bash
make deploy
```

If the computer does not find `m5stick-claude.local`, use the address of the M5StickC, shown in the list of connected devices of your router:

```bash
make deploy DEVICE=DEVICE_IP
```

To see the logs again:

```bash
make logs
```

To compile without uploading:

```bash
make build
```

## Home Assistant (optional)

Everything on the screen works without it. Home Assistant adds brightness control, the battery level and the buttons as entities.

1. In Home Assistant, open **Settings**, then **Devices & services**.
2. If the M5StickC appears as discovered, select **Add**. Otherwise, select **Add integration**, choose **ESPHome** and type `m5stick-claude.local` or the address of the device as the host.
