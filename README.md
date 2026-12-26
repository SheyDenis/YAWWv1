# YAWWv1
YAWWv1 Pebble watchface

https://apps.getpebble.com/en_US/application/56250097851cda8fa100005e

## Development

Requirements: [uv](https://docs.astral.sh/uv/) and Node.js.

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

The version lives in `package.json`; `scripts/get_project_version.py` prints it.

Pull requests to `master` run the checks and a build. Merging releases that version on GitHub, with the `.pbw` and a screenshot per platform.
