# Documentation

- After adding or removing files or directories, ALWAYS update the relevant `README.md` file(s).

# Project

Pebble watchface for the rectangular watches only. The C code is in `src/c/`, PebbleKit JS in `src/pkjs/`. See `README.md` for setup and commands.

- Run `uv run poe check` and `uv run poe build` after code changes. There are no tests yet.
- Use `scripts/pebble.sh`, never `pebble`: the SDK lives in `.pebble/`.
- The version lives in `package.json`: after changing it, run `python3 scripts/get_project_version.py --sync`. Use the `open-pr` skill for pull requests.
- PebbleKit JS must stay ES5 (no arrow functions, template literals or trailing commas): the SDK bundles it with webpack 1.
- After changing `.github/workflows/`, test them in Docker (see `README.md`).
- Never commit an OpenWeatherMap API key: `YOURKEYHERE` in `src/pkjs/index.js` is a placeholder.
