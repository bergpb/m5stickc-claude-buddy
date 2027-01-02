# CLAUDE.md

M5StickC (original, 80×160) that shows Claude Code status. Flow: Claude Code hooks → `claude-stick.sh` → MQTT → ESPHome firmware. See `README.md` for usage and `docs/` for setup.

## Files

- `m5stick.yaml`: ESPHome config. Hardware, MQTT subscriptions, buttons, 200 ms loop.
- `local.yaml`: the options of each user, ignored by git. It loads `m5stick.yaml` as a package, and the Makefile uses it when it exists. Never put personal options in `m5stick.yaml`.
- `buddy.h`: header-only C++. License notices, pet frames, font, `Stick` state machine, drawing.
- `claude-stick.sh`: `hook`, `status`, `install` (asks for the broker credentials if the file is missing), plus internal `publish` and `publish-usage`.
- `kubernetes/`: broker manifests, one file per resource. Apply with kustomize (`-k`), and list new files in `kustomization.yaml`. The ACL is in `configmap.yaml` (`docs/broker.md` has a copy for setups without Kubernetes, so update both) and the LoadBalancer IP in `service.yaml`. The `mosquitto-auth` Secret is not in the manifests: `broker-secret.sh` creates it.
- `broker-secret.sh`: generates the MQTT passwords and writes them to the Secret, `~/.config/mosquitto_pub` and `secrets.yaml`. Never print the passwords or pass them as command arguments.
- `tests/`: `buddy_test.cpp` (pets, states, alerts, buttons, screen), `hooks_test.sh` (every hook event, `status` and `install`, with a fake `mosquitto_pub`) and `config_test.sh` (lists that must match between files, and lines of `m5stick.yaml` that only run on the device).
- `.githooks/pre-commit`: runs `make test` before a commit. Each clone turns it on with `git config core.hooksPath .githooks`.
- `.github/workflows/test.yml`: runs `make test` and shellcheck on every pull request and on `main`.
- `.github/workflows/firmware.yml`: compiles the firmware with the example files when a pull request changes it. Update the ESPHome version there when you update yours.
- `Makefile`: check, build and deploy shortcuts. `make` lists them.
- `docs/*.md`: detailed guides, linked from the README: `broker.md`, `setup.md`, `configuration.md` (options and security) and `troubleshooting.md`.
- `docs/images/`: README images, rendered from `buddy.h`.

## Commands

```bash
make check          # validate the config and the script
make test           # run the tests, needs g++
make build          # check, then compile
make broker-diff    # review before applying
```

Run `make test` after changing `buddy.h`, `claude-stick.sh` or `m5stick.yaml`. When a behavior changes, change or add its test too.

Ask before running `make deploy`, `esphome run` or `upload` (writes to the device), `make broker-apply` or `kubectl apply`, `make broker-secret` (writes passwords, and `ROTATE=1` disconnects the device until it is flashed again), `make script` (replaces the installed script), or `make hooks` or `claude-stick.sh install` (edits `~/.claude/settings.json`).

## MQTT contract

Both topics are retained. If you change a field, update `claude-stick.sh` and `m5stick.yaml` together.

`claude/state`

| Field | Meaning |
|---|---|
| `total`, `run`, `wait` | Session counts. `wait` means waiting for an answer. A session that finished and is open is in neither. A session that asks for approval stays in `run`, because no hook reports the approval. A question (`AskUserQuestion`) is `wait` until it is answered |
| `ts` | Publish time, epoch seconds |
| `ask`, `heart`, `done` | Counters. The device animates when the number changes. `ask` goes up on every permission request |

`claude/usage`: `h5`, `d7`, `ctx` (percent), `r5`, `r7` (reset time, epoch seconds), `cost` (USD), `model`.

## Rules for `claude-stick.sh`

- `hook` must print nothing and exit 0. Claude Code adds `SessionStart` and `UserPromptSubmit` stdout to the model context, and `PermissionRequest` stdout can carry a decision.
- Never answer permission requests. The device is read-only by design.
- Hooks run on every tool call. Keep them fast and publish in the background.
- Each session has its own file under `$XDG_RUNTIME_DIR/claude-stick/s/`. Keep changes under `flock`, because sessions run in parallel.
- Publish a snapshot of the current state, never a delta, so late messages stay correct.
- `rate_limits` can be missing. Keep the last known values instead of publishing null.
- Broker credentials belong in `~/.config/mosquitto_pub`, never in the script or on the command line.

## Rules for `buddy.h`

- Keep the MIT and BSD notices at the top.
- Keep it free of ESPHome includes. Drawing functions are templates that only need `filled_rectangle(x, y, w, h, color)`, so they also compile on a computer.
- Drawing must not change state: the driver may call the display lambda several times per frame.
- The canvas is 160×80 in landscape and 80×160 in portrait (`tall()`). On page 1 in landscape, the pet uses x < 132 and usage takes the rest. In portrait, the pet stays above y = 127.
- Every pet must fit in both, in every state.
- The `OFF` label (`AT` in `stick_draw`) needs a free 23×11 area on every page, in both.
- Each line of a pet is centered by its full length, spaces included. When a pet is not symmetric, give every line of a frame the same length.
- Add new pets at the end of `BUDDIES`, because the device saves the position of the chosen pet. Then update the options of the `Pet` entity in `m5stick.yaml`, `docs/images/pets.png` and the count in the README.
- `ORIENTATIONS` must match the options of the `Orientation` entity in `m5stick.yaml`. `side` follows the same order.
- The font covers printable ASCII only. No accents in on-screen text.
- A pet has six states, in this order: sleep, idle, busy, wait, party, heart. It must match `BuddyMood`.
- `step()` runs every 200 ms. Animation speed depends on it.

## Hardware notes

- The panel needs `offset_width: 26`, `offset_height: 1`, `pad_width: 26`, `pad_height: 1`, `color_order: bgr` and `invert_colors: true`. Without the pads, ESPHome rejects the offsets.
- The AXP192 powers the backlight. Without that component the screen stays dark. It is pinned to a commit, so review the code before updating it.
- GPIO: A 37, B 39, LED 10 (inverted), IR 9 (unused), display 5, 13, 15, 18 and 23, I2C 21 and 22. Warnings about GPIO5, 10 and 15 are expected.
- The original M5StickC has no buzzer. Early units may have an SH200Q motion sensor, which ESPHome does not support, so `orientation: auto` does not work on them.
- The motion sensor (MPU6886) is only read when orientation is `auto`. With the USB port on the left, x is negative.

## Conventions

- Everything is in English: code comments, YAML ids, Home Assistant entity names, on-screen text and docs.
- Renaming an entity changes its id in Home Assistant and breaks automations.
- Never commit `secrets.yaml`, `local.yaml`, `passwd` or `.esphome/`.
- If screens or controls change, update the images and the README. If options or entities change, update `docs/configuration.md` and `local.yaml.example`.
- Commit messages follow [Conventional Commits](https://www.conventionalcommits.org): `type(scope): summary`, in lowercase and the imperative, with no period at the end.
  - Types: `feat`, `fix`, `docs`, `refactor`, `chore`.
  - Scopes (optional): `firmware` (`m5stick.yaml`, `buddy.h`), `hooks` (`claude-stick.sh`), `broker` (`kubernetes/`, `broker-secret.sh`).
  - Add `!` when users must act after updating, such as a renamed Home Assistant entity or MQTT field: `feat(firmware)!: rename entities`.

## Pull requests

The title follows the commit message rules above. Write the description with this template:

```markdown
One short paragraph: the problem, and what the user saw because of it.

**What changes**

- One visible behavior per bullet, in plain words

**MQTT:** fields added, removed or renamed in `claude/state` or `claude/usage`.

**After merging:** commands to run, and what must be updated together.

**Merge #N first.** Why.

**Tested**

- What was checked, and the result
- What was not tested, such as "Not tested on the device yet"
```

- Leave out the MQTT, "After merging" and "Merge #N first" lines when they do not apply.
- Keep each paragraph and bullet on a single line, because GitHub shows every line break.
- List only tests that were really run.
