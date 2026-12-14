#!/usr/bin/env bash
# Usage: ./build.sh [build|test|configure|clean|rebuild] [Debug|Release] [cmake args...]
# Examples:
#   ./build.sh test
#   ./build.sh test Debug -DC_DEBURGGER_SANITIZE=ON
#   BUILD_DIR=build-asan ./build.sh test Debug -DC_DEBURGGER_SANITIZE=ON
set -euo pipefail

cd "$(dirname "$0")"

BUILD_DIR=${BUILD_DIR:-build}
COMMAND=${1:-build}
BUILD_TYPE=${2:-Debug}
shift $(( $# < 2 ? $# : 2 ))
CMAKE_ARGS=("$@")

configure() {
  cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE" "${CMAKE_ARGS[@]}"
}

build() {
  configure
  cmake --build "$BUILD_DIR" --parallel
}

run_tests() {
  build
  local status=0
  for test_bin in "$BUILD_DIR"/test/c_deburgger_test_*; do
    [[ -x "$test_bin" ]] || continue
    "$test_bin" --verbose || status=1
  done
  return "$status"
}

clean() {
  rm -rf "$BUILD_DIR"
}

case "$COMMAND" in
  build)     build ;;
  test)      run_tests ;;
  configure) configure ;;
  clean)     clean ;;
  rebuild)   clean; build ;;
  *)
    echo "usage: $0 [build|test|configure|clean|rebuild] [Debug|Release] [cmake args...]" >&2
    exit 1
    ;;
esac
