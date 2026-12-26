#!/usr/bin/env bash
# Builds and runs the C unit tests of unittests/ on the host. Conan fetches their dependencies.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
conan profile detect --exist-ok
conan install unittests --output-folder=cmake-build-unittests/conan --build=missing -s build_type=Debug
cmake --preset unittests
cmake --build --preset unittests
ctest --preset unittests
