# YAWWv1
YAWWv1 Pebble watchface: time, date, a two week calendar, battery and Bluetooth status, and the local weather. Runs on the
rectangular watches (aplite, basalt, diorite, emery, flint).

[Pebble Appstore](https://apps.repebble.com/yawwc_56250097851cda8fa100005e)

## Known issues

- No weather: `src/pkjs/index.js` has a placeholder OpenWeatherMap key (`YOURKEYHERE`), also in the released builds, so the phone logs
  `TypeError`s. To get weather, replace it locally before building, and don't commit the key.
- The layout is fixed at 144x168, so on emery (200x228) it only fills the top left corner.
- The aplite screenshot can show the wrong date.

## Development

Requirements: [uv](https://docs.astral.sh/uv/) and Node.js. The emulator also needs SDL2, GLib, pixman, zlib and sndio, see the
[Pebble SDK docs](https://developer.repebble.com/sdk/).

```bash
scripts/install-sdk.sh       # pebble-tool into .venv/, the Pebble SDK into .pebble/
uv run poe build             # build/YAWWv1.pbw
uv run poe run [platform]    # emulator: aplite, basalt (default), diorite, emery, flint
uv run poe screenshots       # screenshots/, one per platform
```

Use `scripts/pebble.sh` instead of `pebble`, so the SDK in the repo is used.

### Checks

```bash
uv run poe check     # all the pre-commit hooks on all files; fixes files in place where it can
uv run poe format    # formatters only
```

ruff covers the Python files, including `wscript`.

The version lives in `package.json`; `scripts/get_project_version.py` prints it.

Pull requests to `master` run the checks and a build. Merging releases that version on GitHub, with the `.pbw` and a screenshot per platform.
