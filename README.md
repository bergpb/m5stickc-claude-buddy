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

You can hide the clock page or keep the screen always on. See [Configuration](docs/configuration.md).

When Claude asks for an approval, the red LED blinks 3 times and the pet shows "Needs you" for 6 seconds. The alert does not stay on, because Claude Code does not report when you approve.

When Claude asks you a question with options to choose from, the alert stays on until you answer.

When Claude finishes and waits for your next message, there is no alert. The pet only celebrates when the task took 30 seconds or more.

Usage numbers turn yellow at 75% and red at 90%. The context bar turns yellow at 70% and red at 85%.

### No connection

![No connection](docs/images/offline.png)

After 10 seconds without the MQTT broker, a red `OFF` label shows on every page, because the values may be old. The LED stops blinking too. Everything comes back when the device connects again.

The device cannot tell when only your computer is offline.

### Orientation

![Portrait pages](docs/images/portrait.png)

The screen works in landscape and in portrait, with the USB port on any side. It can also turn on its own when you turn the device. See [Orientation](docs/configuration.md#orientation).

### Pet states

![Pet states](docs/images/states.png)

For the hearts, the 5 seconds count from the request, so they include the time you take to approve it.

### Pets

![Pets](docs/images/pets.png)

Press B to switch between the 24 pets. The name shows for 3 seconds. The device remembers the one you choose. You can also change it in `local.yaml` or [in Home Assistant](docs/configuration.md#pet).

## Requirements

- Original M5StickC (not Plus or Plus2) and a USB-A to USB-C cable
- 2.4 GHz Wi-Fi
- An MQTT broker. See [how to set one up](docs/broker.md), with or without Kubernetes
- Internet access for the M5StickC, because the clock is set from public NTP servers
- Optional: Home Assistant, for brightness control. See [Home Assistant](docs/setup.md#home-assistant-optional)
- On the computer running Claude Code: `bash`, `git`, `make`, `jq`, `flock` and `mosquitto_pub`
- Claude Code 2.1.335 or later, for the `Interrupt` hook
- ESPHome. Tested with 2026.12.3

The 5-hour and 7-day numbers need a Claude Pro or Max plan. They appear after the first response of a session.

Install the computer tools from a terminal. On Fedora:

```bash
sudo dnf install git make mosquitto jq pipx vim
```

On Debian or Ubuntu:

```bash
sudo apt install git make mosquitto mosquitto-clients jq pipx vim
```

If the case is opening or bulging, do not charge the device. The battery may be swollen.

## Setup

Download the project and enter its folder. Run every command of the guides from there:

```bash
git clone git@github.com:bergpb/m5stickc-claude-buddy.git
cd m5stickc-claude-buddy
```

1. **MQTT broker.** This program passes messages from your computer to the device. Follow [MQTT broker](docs/broker.md) to set one up with Kubernetes, without it, or to use one you already have.
2. **Claude Code hooks.** Connect Claude Code to the broker:

   ```bash
   make hooks
   ```

   It asks for the broker address and the password of the `claude` user, and tests them. If you ran `make broker-secret`, it does not need to ask.

   `make hooks` keeps your other hooks, but **replaces your current `statusLine`**, the status bar at the bottom of Claude Code. See [how to check that it works](docs/setup.md#check-that-messages-arrive).
3. **Firmware.** This is the program that runs on the M5StickC. Install ESPHome, the tool that builds it:

   ```bash
   pipx install esphome
   pipx ensurepath
   ```

   Close the terminal, open a new one and go back to the project folder. Then create your settings file and open it:

   ```bash
   cp -n secrets.yaml.example secrets.yaml
   vim secrets.yaml
   ```

   Press `i` and fill in `wifi_ssid`, `wifi_password`, `mqtt_broker` and `mqtt_password`, keeping the quotes. Then press `Esc`, type `:wq` and press `Enter` to save. See [what each value means](docs/setup.md#firmware).

   Connect the M5StickC with the USB cable and find its port:

   ```bash
   ls /dev/ttyUSB*
   ```

   Flash it, using the port from the last command. The first time takes several minutes:

   ```bash
   make deploy DEVICE=/dev/ttyUSB0
   ```

   The command ends by showing the logs. Press `Ctrl+C` to leave them. Later updates can go over Wi-Fi, without the cable:

   ```bash
   make deploy
   ```
4. **Home Assistant (optional).** [Add the device](docs/setup.md#home-assistant-optional) through the ESPHome integration.

## Security

The broker has no TLS, over-the-air updates have no password, and the API that Home Assistant uses is not encrypted. Keep the device and port 1883 inside your network. See [Security](docs/configuration.md#security) for what each MQTT user can do and how to protect updates and the API.

## Documentation

- [MQTT broker](docs/broker.md): with Kubernetes, without it, and replacing the passwords
- [Setup](docs/setup.md): hooks, firmware and Home Assistant in detail
- [Configuration](docs/configuration.md): pet, clock, screen, orientation and time zone options, entities and security
- [Troubleshooting](docs/troubleshooting.md): common problems

## Files

| File | Purpose |
|---|---|
| `m5stick.yaml` | ESPHome firmware configuration |
| `buddy.h` | Pets, pages, buttons and drawing code |
| `claude-stick.sh` | Publishes Claude Code state to MQTT |
| `kubernetes/` | MQTT broker for k3s with MetalLB, applied with kustomize |
| `broker-secret.sh` | Generates the MQTT passwords (`make broker-secret`) |
| `local.yaml.example` | Template for `local.yaml`, with your options |
| `secrets.yaml.example` | Template for `secrets.yaml` |
| `tests/` | Tests for the pets, the device logic and the hooks (`make test`) |
| `Makefile` | Check, build and deploy commands. Run `make` to list them |

## Contributing

Every pull request runs `make test`, which sends nothing to the device or the broker. To run it on your computer, install a C++ compiler:

```bash
# Fedora
sudo dnf install gcc-c++ libasan libubsan
# Debian, Ubuntu
sudo apt install g++
```

To run it before each commit too:

```bash
git config core.hooksPath .githooks
```

## Credits

- Pet artwork and animations: based on [anthropics/claude-desktop-buddy](https://github.com/anthropics/claude-desktop-buddy), MIT, and redrawn for this project. The alien, bat, bug, crab, frog and sprout were made for this project
- 5×7 font: [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library), BSD 2-Clause
- Power management: [realholgi/esphome-axp192](https://github.com/realholgi/esphome-axp192), downloaded at build time

The MIT and BSD notices are at the top of `buddy.h` and must stay there.

## License

[MIT](LICENSE). The bundled pet artwork and font keep their own licenses, listed in [Credits](#credits).
