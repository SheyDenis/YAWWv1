#!/usr/bin/env bash
# Runs pebble-tool with the SDK kept in this repo (.pebble/) instead of ~/.local/share/pebble-sdk.
set -euo pipefail
# The repository root.
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
# pebble-tool stores its SDKs under $XDG_DATA_HOME/pebble-sdk (unless a legacy ~/.pebble-sdk exists).
export XDG_DATA_HOME="$ROOT/.pebble"
# CMakeLists.txt is only for the IDE: without this, pebble-tool builds with CMake instead of waf.
export PEBBLE_USE_WAF=1
exec uv run --project "$ROOT" pebble "$@"
