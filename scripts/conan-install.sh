#!/usr/bin/env bash
# Installs the dependencies of conanfile.txt, for the C unit tests. Conan's home and output are in build/.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
export CONAN_HOME="$PWD/build/conan2"
conan profile detect --exist-ok
conan install . --output-folder=build/conan --build=missing -s build_type=Debug
