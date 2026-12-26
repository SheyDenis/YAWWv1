"""Print the project version from `package.json`, which the Pebble SDK builds with."""

import json
from pathlib import Path


def get_project_root() -> Path:
    """Return the root directory of the repository."""
    return Path(__file__).resolve().parent.parent


def print_project_version() -> None:
    """Print the project version to stdout."""
    with (get_project_root() / 'package.json').open(encoding='utf-8') as fh:
        data = json.load(fh)
    print(data['version'])


if __name__ == '__main__':
    print_project_version()
