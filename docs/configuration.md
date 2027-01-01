# Configuration

Your options go in `local.yaml`, so that updating the project does not touch them. Create the file and open it ([how to use vim](setup.md#editing-files-with-vim)). If it already exists, it is kept:

```bash
cp -n local.yaml.example local.yaml
vim local.yaml
```

Under `substitutions`, write only the options that you want to change. The others keep the default from `m5stick.yaml`:

| Option | Default | Meaning |
|---|---|---|
| `pet` | `cat` | Pet on the screen. The [picture of the pets](images/pets.png) shows the names. See [Pet](#pet) |
| `clock_after` | `60000` | Time with no session before the clock, in milliseconds. `60000` is 1 minute |
| `off_after` | `1800000` | Time with no session before the screen turns off, in milliseconds. `1800000` is 30 minutes |
| `show_clock` | `"true"` | `"false"` removes the clock page. With no session, the sleeping pet shows instead |
| `keep_screen_on` | `"false"` | `"true"` never turns the screen off, and `off_after` is ignored |
| `orientation` | `landscape` | Side of the screen that stays up. See [Orientation](#orientation) |
| `timezone` | `America/Fortaleza` | Time zone of the clock, as a [TZ database name](https://en.wikipedia.org/wiki/List_of_tz_database_time_zones) |

Keep the quotes around the values that have them. Without the quotes in `show_clock` and `keep_screen_on`, the firmware does not compile.

Keep the `packages` lines, which load `m5stick.yaml`. Then send the changes to the M5StickC:

```bash
make deploy
```

For advanced users, environment variables read by `claude-stick.sh`:

| Variable | Default | Meaning |
|---|---|---|
| `CLAUDE_STICK_TOPIC` | `claude` | MQTT topic prefix. Also change it in `m5stick.yaml` and in the broker ACL |

Home Assistant entities: `Brightness`, `Screen`, `Pet`, `Orientation`, `Battery`, `Chip temperature` (well above room temperature), `Button A` and `Button B`.

## Pet

There are three ways to change the pet:

- Press B on the device
- Change the `Pet` entity in Home Assistant
- Change `pet` in `local.yaml` and run `make deploy`

The last change wins, and it is kept after a restart. Running `make deploy` without changing `pet` keeps the pet you chose on the device or in Home Assistant.

## Orientation

| Value | USB port |
|---|---|
| `landscape` | On the left |
| `portrait` | At the bottom |
| `landscape_flipped` | On the right |
| `portrait_flipped` | At the top |
| `auto` | Any side. The screen turns about 1 second after you turn the device |

`auto` needs the device standing or leaning. Flat on a table, it keeps the last orientation. It is the only value that uses the motion sensor, which sleeps the rest of the time. Some early units have a motion sensor that ESPHome does not support, so use one of the other values on them.

You can also change the `Orientation` entity in Home Assistant, without running `make deploy`. That choice is kept after a restart, until you change `orientation` in `local.yaml`.

## Battery

The device is made to stay on USB power. To protect the battery, it stops charging above 3.85 V and starts again below 3.70 V. So the battery level stays between about 64% and 77%, and does not reach 100%. After an update from an older version, the level can take days to go down.

## Security

- The broker has no TLS, so messages travel in plain text. They contain session counts, usage, cost and the model name, but no commands. Keep port 1883 inside your network.
- The `claude` user can only publish, to `claude/#`. The `stick` user can read `claude/#`, and read and write its own `m5stick-claude/#`.
- Over-the-air updates have no password by default. See [Require a password for updates](#require-a-password-for-updates).
- The API that Home Assistant uses is not encrypted, so other devices on your network can connect to the M5StickC. See [Require a key for the API](#require-a-key-for-the-api).

### Require a password for updates

1. Open `secrets.yaml`:

   ```bash
   vim secrets.yaml
   ```

   Add this line with a password of your choice:

   ```yaml
   ota_password: "YOUR_PASSWORD"
   ```

2. Open `local.yaml`, created as shown in [Configuration](#configuration):

   ```bash
   vim local.yaml
   ```

   Add these lines at the end. ESPHome then warns that it merged two `ota` configurations, which is expected:

   ```yaml
   ota:
     - platform: esphome
       password: !secret ota_password
   ```

3. Send the change to the M5StickC:

   ```bash
   make deploy
   ```

### Require a key for the API

1. Create a key and copy it:

   ```bash
   openssl rand -base64 32
   ```

2. Open `secrets.yaml`:

   ```bash
   vim secrets.yaml
   ```

   Add this line with the key:

   ```yaml
   api_encryption_key: "YOUR_KEY"
   ```

3. Open `local.yaml`, created as shown in [Configuration](#configuration):

   ```bash
   vim local.yaml
   ```

   Add these lines at the end:

   ```yaml
   api:
     encryption:
       key: !secret api_encryption_key
   ```

4. Send the change to the M5StickC. Home Assistant then asks for the key:

   ```bash
   make deploy
   ```
