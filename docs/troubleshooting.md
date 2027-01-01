# Troubleshooting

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
