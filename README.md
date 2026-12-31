# Yet Another Weather Watchface (YAWW)
YAWW Pebble watchface: time, date, a two week calendar, battery and Bluetooth status, and the local weather. Runs on the
rectangular watches (aplite, basalt, diorite, emery, flint).

The [old app in the Pebble Appstore](https://apps.repebble.com/yawwc_56250097851cda8fa100005e) is the version from before the
Pebble shutdown. I lost access to its developer account. Its code is at
[`a3aaee6`](https://github.com/SheyDenis/YAWW/tree/a3aaee6dcea24055e2a88f683d2c1c6dfe3dad33), the last commit before the changes.

This repo will be refactored again once a Pebble SDK with CMake support is released. See the
[docs](https://github.com/coredevices/PebbleOS/blob/main/docs/sdk/app_build.md), the
[SDK commit](https://github.com/coredevices/PebbleOS/commit/f007619de9208dc564397ef912908c1fc19bdec4), and the pebble-tool
[commit](https://github.com/coredevices/pebble-tool/commit/5839660d6e607157d810c08e8c9e8603b5cd3d47) and
[5.2.0 release](https://github.com/coredevices/pebble-tool/releases/tag/v5.2.0).

## Known issues

- No weather: the watchface needs your own OpenWeatherMap API key, set in its settings. Until then it shows `No API key.`
- The aplite screenshot can show the wrong date.

## LLM skills

[Claude Code](https://claude.com/claude-code) skills in `.claude/skills/`:

- `open-pr`: bumps the version, runs the checks and opens a pull request.
- `pebble-sdk-updates`: summarizes newer Pebble SDK and pebble-tool releases, and whether CMake support is out.

Coding rules are in `.claude/rules/`: the comment guidelines for all files, and per language ones in `languages/`. The
pre-commit hooks check the parts of them that can be checked. `disabled-code.md` says how to disable code.

## Development

Requirements: [uv](https://docs.astral.sh/uv/) and Node.js. The C unit tests also need a host C compiler, and `uv run poe check` needs Doxygen. The emulator also needs SDL2, GLib, pixman, zlib and sndio, see the
[Pebble SDK docs](https://developer.repebble.com/sdk/).

```bash
scripts/install-sdk.sh       # pebble-tool into .venv/, the Pebble SDK into .pebble/
uv run poe build             # build/YAWW.pbw, named after the checkout directory
uv run poe run [platform]    # emulator: aplite, basalt (default), diorite, emery, flint
uv run poe screenshots       # screenshots/, per platform with the widest positive and negative weather
```

Use `scripts/pebble.sh` instead of `pebble`, so the SDK in the repo is used.

### Code layout

In `src/c/`, where headers are included by their path from `src/c/`:

- `yaww.c`: startup, shutdown and the clock ticks.
- `ui/`: `main-window.c` places the elements on the window, one `*-layer.c` each: the title bar (Bluetooth and battery), the
  time, the date, the weather and the calendar. An element keeps its layers to itself and offers a `struct UiLayer`
  (`ui-layer.h`) plus its own update functions. Positions are written for 144x168 and scaled to the display with
  `SCALE_X()` and `SCALE_Y()`.
- `weather.c`: the data of the last received weather, its persistence and its failed updates.
- `settings.c`: the settings, their validation and persistence.
- `messaging.c`: the messages with the phone. Their keys, and those of the persistent storage, are in `keys.h`, the message keys' names in `keys.c`.
- `bluetooth.c`: the connection state and its vibrations.
- `utils/`: helpers, e.g. `clock.c` for the clock texts and `pebble-strings.c` for the names of the SDK's enums in the logs.

### Logging

`src/c/logging.h` has `LOG_ERROR()`, `LOG_WARNING()`, `LOG_INFO()`, `LOG_DEBUG()` and `LOG_DEBUG_VERBOSE()`, filtered by
the level of `g_logger`, which starts at `DEFAULT_LOG_LEVEL` (info, in `src/c/constants.h`) and is changed with
`g_logger.set_log_level()`. Use the
macros instead of `APP_LOG()`. Read the output with `scripts/pebble.sh logs`. The level is a setting: choose debug there to
see the debug messages. What is logged before the stored settings are loaded uses the default level.

The phone code logs with `src/pkjs/log.js`: `log.error()`, `log.warn()`, `log.info()`, `log.debug()` and `log.verbose()`,
with the same level names as the watch. It starts at info and follows the watch's level from its first request. Use it instead of
`console.log()`, and never pass it API keys, request URLs, response bodies or the location.

### Units

`src/c/units.h` has the temperature and wind units, the temperature conversion, and for each unit a name
for the logs (`*_to_string()`) and a short label for the watchface (`*_to_display()`). The defaults, Celsius and meters per second, are in `src/c/constants.h`.

### Settings

`src/c/settings.h` holds the settings in the `g_settings` singleton: the OpenWeatherMap API key, the units, the calendar's
first day, the vibrations, the backlight at startup, the highlighting of old weather, the retries and the weather update
interval, and the log level. Their defaults are in `src/c/constants.h`. `dump_settings_to_string()` formats them for the logs, with the key
masked; the watchface logs it at startup at debug level.

They are changed in the settings of the watchface in the Pebble app. The page is built with
[Clay](https://github.com/pebble-dev/clay) from `src/pkjs/settings-config.js`, whose own buttons (show the key, cancel, reset to
the defaults) are in `settings-page.js`. Nothing changes until Save: the phone then sends the settings to the watch, which
stores them and requests the weather again. The page is local, nothing of it is hosted. To open it for a running emulator:

```bash
scripts/pebble.sh emu-app-config --emulator basalt
```

With each weather request the watch sends the phone the API key, the units and its log level. The phone converts the
weather to those units, and both sides log their messages at debug level, with the key masked. Without a key, nothing is
requested.

### Unused variables

Mark them with `MAYBE_UNUSED(name);` from `src/c/utils/attributes.h`, not with a bare `(void)` cast.

### C unit tests

They need the dependencies of `conanfile.txt`, which `scripts/conan-install.sh` installs. `scripts/unittests.sh` runs it, then
builds and runs the tests:

```bash
uv run scripts/unittests.sh
```

The sources that use the SDK compile against its `pebble.h`, so install the SDK and run `uv run poe build` once before, and
again after a clean.

The same, step by step (`conan-install.sh` is only needed the first time, after `conanfile.txt` changes and after a clean):

```bash
uv run scripts/conan-install.sh
uv run cmake --preset unittests
uv run cmake --build --preset unittests
uv run ctest --preset unittests
```

### CLion

CMake is only there for code insight and the C unit tests, waf still builds the watchface. Install the SDK and run `uv run poe build` once, for the
generated headers. Then open the directory in CLion and enable one of the platform profiles from `CMakePresets.json` (Settings,
Build, Execution, Deployment, CMake).

The defines of each platform are copied from waf into `cmake/PebbleDefinitions.cmake`: update them with the SDK.

`cmake/CMakeUtils.cmake` and `cmake/CompilerUtils.cmake` are adapted for C from
[cpp-utils](https://github.com/SheyDenis/cpp-utils). Their warnings are stricter than waf's, so CLion reports more than `poe build`.

### Checks

```bash
uv run poe check     # all the pre-commit hooks on all files; fixes files in place where it can
uv run poe check-python    # ruff, mypy and xenon, without changing anything
uv run poe test      # JS and C unit tests
uv run poe format    # formatters only
```

clang-tidy (`.clang-tidy`, run by `scripts/clang-tidy.sh`) checks the C sources for each platform and fails on any finding. It
needs the headers generated by `uv run poe build`, as do the C unit tests, so build once before `uv run poe check` and
`uv run poe test`.

ruff (`ruff.toml`) and xenon cover the Python files, including `wscript`. mypy checks `scripts/`.

The tests in `test/js/` cover `src/pkjs/` with Node's built-in test runner. The Pebble, XHR and geolocation APIs are mocked, so
they need no SDK, emulator or network.

The [cmocka](https://cmocka.org/) tests in `unittests/` cover the logger, the units, the
settings, the weather, the messages with the phone, the Bluetooth state, the UI elements and their order in the window. `scripts/unittests.sh` (part of `poe test`) gets the
dependencies of `conanfile.txt` with [Conan](https://conan.io/)
(`scripts/conan-install.sh`), then builds and runs the tests on
the host. The sources that use the SDK compile against its real `pebble.h`, with `unittests/fakes/` mocking the functions. Those tests run twice, as for basalt (144x168) and emery (200x228). All of them are built with AddressSanitizer and UndefinedBehaviorSanitizer. They use the `unittests` preset, which turns on
`BUILD_TESTING`; CLion can use it too, after the script ran once. Everything goes into `build/`, including Conan's home
(`build/conan2`), so `scripts/pebble.sh clean` removes it too. The first run, and the first after a clean, need the network.

The version lives in `package.json`, and pull requests fail if the other places don't match it:

```bash
python3 scripts/get_project_version.py           # print it
python3 scripts/get_project_version.py --sync    # copy it to pyproject.toml and the lock files
python3 scripts/get_project_version.py --check   # check that they match
```

Pull requests to `master` run the checks, the tests and a build. Merging releases that version on GitHub, with the `.pbw` and two screenshots per platform.

### Testing the workflows in Docker

[`act`](https://nektosact.com/) runs the workflows from `.github/workflows/` in Docker (`.actrc` picks the image). On Arch:
`sudo pacman -S act`. It needs a running Docker daemon.

```bash
act pull_request -W .github/workflows/build_checks.yml    # pull request checks
act push -W .github/workflows/release.yml                 # release job, without publishing
```

- It runs a copy of your working tree, so uncommitted changes are included and nothing in the repo is modified.
- The `Release` step is skipped under `act`. Don't pass a `GITHUB_TOKEN` anyway.
- To look at the screenshots, keep the container with `--reuse`, then copy them out and remove it:

```bash
container="$(docker ps -a --filter name=act-Release --format '{{.Names}}')"
docker cp "$container:$PWD/screenshots" /tmp/yaww-screenshots
docker rm -f "$container"
```

It catches most breakage before a push: workflow errors, a setup that only works on your machine, missing packages and a failing
headless emulator. Two things are only tested on GitHub: its runner image, which differs from `act`'s, and publishing the release.
