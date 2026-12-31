# Documentation

- After adding or removing files or directories, ALWAYS update the relevant `README.md` file(s).

# Project

Pebble watchface for the rectangular watches only. The C code is in `src/c/`, PebbleKit JS in `src/pkjs/`. See `README.md` for setup and commands.

- Run `uv run poe build`, `uv run poe check` and `uv run poe test` after code changes, building first: the others need its
  generated headers. The tests in `test/js/` cover `src/pkjs/`, the ones in `unittests/` the C code.
- The watchface must look the same on every platform: the same fonts and font weights everywhere (no platform gets a different
  one for any reason), the same font size ratios, and every layer at the same relative position. Compare the screenshots of all
  platforms after any layout change.
- Mock data must be generic, never taken from the environment or the user. Locations are random or predefined, such as a well-known monument.
- Use `scripts/pebble.sh`, never `pebble`: the SDK lives in `.pebble/`.
- The version lives in `package.json`: after changing it, run `python3 scripts/get_project_version.py --sync`. Use the `open-pr` skill for pull requests.
- PebbleKit JS must stay ES2015 (no optional chaining, object spread, `catch {}` without a binding or trailing commas): the SDK bundles it with webpack 1, which doesn't transpile. Runtime APIs stay ES5 (`tsconfig.json`).
- After changing `.github/workflows/`, test them in Docker (see `README.md`).
- Never commit an OpenWeatherMap API key: it is set in the settings page, and the default in `src/c/constants.h` stays empty.
