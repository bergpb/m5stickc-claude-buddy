# Troubleshooting

| Problem | Try this |
|---|---|
| ESPHome fails to install on a very new Python | Use [Python 3.13](#install-esphome-with-python-313) |
| `Permission denied` on `/dev/ttyUSB0` | Add your user to the `dialout` group, as shown in [Firmware](setup.md#firmware) |
| Device does not power on, or `ls /dev/ttyUSB*` finds nothing | Use a USB-A to USB-C cable that carries data, and try another USB port |
| `Could not connect` in `make hooks` | Check the address and the password. Then check that the broker is running and that port 1883 is open in its firewall, as shown in [MQTT broker](broker.md) |
| `Lookup error` from `mosquitto_pub` | The broker name does not resolve. Use its IP address |
| Clock stays at `--:--` | The M5StickC cannot reach the NTP servers. Allow UDP port 123, or set `servers` under `time` in `m5stick.yaml` |
| `OFF` on the screen | The device cannot reach the broker. Check the Wi-Fi, that the broker is running, and `mqtt_broker`, `mqtt_user` and `mqtt_password` in `secrets.yaml` |
| Usage stays at 0 | Wait for the first response, then [check that messages arrive](setup.md#check-that-messages-arrive) in `claude/usage` |
| Pet never wakes up | Open a new Claude Code session, then [check that messages arrive](setup.md#check-that-messages-arrive) in `claude/state` |
| Wrong colors or shifted image | Check `color_order`, `invert_colors` and `dimensions` against this repository |

If the case is opening or bulging, do not charge the device. The battery may be swollen.

## Install ESPHome with Python 3.13

On Fedora, install Python 3.13 first:

```bash
sudo dnf install python3.13
```

Then install ESPHome with it:

```bash
pipx install --python python3.13 esphome
```
