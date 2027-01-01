# Configuration

These options are at the top of `m5stick.yaml`. Edit them with `vim m5stick.yaml` ([how to use vim](setup.md#editing-files-with-vim)), then run `make deploy`:

| Option | Default | Meaning |
|---|---|---|
| `pet` | `cat` | Pet used on the first boot |
| `clock_after` | `60000` | Milliseconds with no session before the clock |
| `off_after` | `1800000` | Milliseconds with no session before the screen turns off |
| `show_clock` | `"true"` | `"false"` removes the clock page. With no session, the sleeping pet shows instead |
| `keep_screen_on` | `"false"` | `"true"` never turns the screen off, and `off_after` is ignored |
| `timezone` | `America/Fortaleza` | Time zone of the clock, as a [TZ database name](https://en.wikipedia.org/wiki/List_of_tz_database_time_zones) |

For advanced users, environment variables read by `claude-stick.sh`:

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
