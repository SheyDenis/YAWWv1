#!/usr/bin/env bash
# Builds, then takes screenshots on each platform's emulator into screenshots/, with the widest weather texts: one with the
# widest positive temperatures, one with the widest negative ones.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
scripts/pebble.sh build
version="$(python3 scripts/get_project_version.py)"
# Common to the screenshots of a run.
timestamp="$(date +%Y%m%d-%H%M%S)"
mkdir -p screenshots

# Sends the watch on emulator $1 weather with $2 as all the temperatures, and saves a screenshot with the suffix $3. The
# numbers before the values are the message keys of package.json.
capture() {
  scripts/pebble.sh send-app-message --emulator "$1" \
    --int 0=86340 1=86340 2="$2" 3="$2" 4="$2" 5=999 6=100 7=100 --string 10=Thunderstorm
  scripts/pebble.sh screenshot --emulator "$1" --no-open "screenshots/$1_${version}_${timestamp}_$3.png"
}

for platform in aplite basalt diorite emery flint; do
  scripts/pebble.sh install --emulator "$platform"
  scripts/pebble.sh emu-set-time --emulator "$platform" 10:10:00
  # Without a key, the watchface shows that instead of the condition. The key is made up.
  scripts/pebble.sh send-app-message --emulator "$platform" --string 11=mock-api-key
  capture "$platform" 200 positive
  capture "$platform" -200 negative
  scripts/pebble.sh kill
done
