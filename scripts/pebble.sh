#!/usr/bin/env bash
# Runs pebble-tool with the SDK kept in this repo (.pebble/) instead of ~/.local/share/pebble-sdk.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# pebble-tool stores its SDKs under $XDG_DATA_HOME/pebble-sdk (unless a legacy ~/.pebble-sdk exists).
export XDG_DATA_HOME="$ROOT/.pebble"
exec uv run --project "$ROOT" pebble "$@"
