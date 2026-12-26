#!/usr/bin/env bash
# Installs pebble-tool and the dev tools (via uv) and the Pebble SDK into this repo. Usage: scripts/install-sdk.sh [sdk-version]
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
uv sync --project "$ROOT" --locked
"$ROOT/scripts/pebble.sh" sdk install "${1:-4.44}"
