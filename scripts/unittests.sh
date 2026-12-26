#!/usr/bin/env bash
# Builds and runs the C unit tests of unittests/ on the host.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
scripts/conan-install.sh
cmake --preset unittests
cmake --build --preset unittests
ctest --preset unittests
