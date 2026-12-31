#!/usr/bin/env bash
# Installs pebble-tool and the dev tools (via uv and npm) and the Pebble SDK into this repo. Usage: scripts/install-sdk.sh [sdk-version]
set -euo pipefail
# The repository root.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
uv sync --project "$ROOT" --locked
# JS dev tools (biome, typescript); the watchface itself has no npm dependencies.
npm ci --prefix "$ROOT"
"$ROOT/scripts/pebble.sh" sdk install "${1:-4.44}"
