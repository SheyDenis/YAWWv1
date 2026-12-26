"""Print the project version from `package.json`, which the Pebble SDK builds with.

`--sync` copies it to the other places that record it, `--check` verifies that they all match.
A new place needs a line in `get_other_versions` and in `sync_versions`.
"""

import argparse
import json
import re
import subprocess
import sys
import tomllib
from pathlib import Path
from typing import Any


def get_project_root() -> Path:
    """Return the root directory of the repository."""
    return Path(__file__).resolve().parent.parent


def read_json(name: str) -> dict[str, Any]:
    """Parse a JSON file of the repository."""
    with (get_project_root() / name).open(encoding='utf-8') as fh:
        data: dict[str, Any] = json.load(fh)
    return data


def read_toml(name: str) -> dict[str, Any]:
    """Parse a TOML file of the repository."""
    with (get_project_root() / name).open('rb') as fh:
        return tomllib.load(fh)


def get_project_version() -> str:
    """Return the version every other place has to match."""
    version: str = read_json('package.json')['version']
    return version


def get_other_versions() -> dict[str, str]:
    """Return the version recorded in each of the other places."""
    pyproject = read_toml('pyproject.toml')['project']
    package_lock = read_json('package-lock.json')
    uv_lock = read_toml('uv.lock')
    return {
        'pyproject.toml': pyproject['version'],
        'uv.lock': next(package['version'] for package in uv_lock['package'] if package['name'] == pyproject['name']),
        'package-lock.json': package_lock['version'],
        'package-lock.json (root package)': package_lock['packages']['']['version'],
    }


def check_versions() -> bool:
    """Report the places that don't match `package.json`, and return whether all of them do."""
    version = get_project_version()
    mismatches = {place: other for place, other in get_other_versions().items() if other != version}
    for place, other in mismatches.items():
        print(f'{place} has version {other}, package.json has {version}', file=sys.stderr)
    if mismatches:
        print('Run: python3 scripts/get_project_version.py --sync', file=sys.stderr)
    return not mismatches


def sync_versions() -> None:
    """Copy the version of `package.json` to the other places."""
    root = get_project_root()
    pyproject = root / 'pyproject.toml'
    text, count = re.subn(
        r'(?m)^(\[project\]\n(?:(?!\[).*\n)*?version = ")[^"]*',
        lambda match: match[1] + get_project_version(),
        pyproject.read_text(encoding='utf-8'),
    )
    if count != 1:
        sys.exit('No version found in the [project] table of pyproject.toml')
    pyproject.write_text(text, encoding='utf-8')
    # The lock files are left to their tools.
    subprocess.run(['uv', 'lock'], cwd=root, check=True)
    subprocess.run(['npm', 'install', '--package-lock-only', '--ignore-scripts'], cwd=root, check=True)


def main() -> None:
    """Print, sync or check the project version."""
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--sync', action='store_true', help='copy the version from package.json to the other places')
    group.add_argument('--check', action='store_true', help='fail if a place has a different version')
    args = parser.parse_args()

    if args.sync:
        sync_versions()
    if args.sync or args.check:
        sys.exit(0 if check_versions() else 1)
    print(get_project_version())


if __name__ == '__main__':
    main()
