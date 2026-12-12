#!/usr/bin/env bash
# Usage: ./build.sh [build|test|clean|rebuild] [Debug|Release]
#   build    configure + build (default)
#   test     build then run all tests
#   clean    remove the build directory
#   rebuild  clean then build
set -euo pipefail

cd "$(dirname "$0")"

BUILD_DIR=build
COMMAND=${1:-build}
BUILD_TYPE=${2:-Debug}

configure() {
  cmake -S . -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE="$BUILD_TYPE"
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
  build)   build ;;
  test)    run_tests ;;
  clean)   clean ;;
  rebuild) clean; build ;;
  *)
    echo "usage: $0 [build|test|clean|rebuild] [Debug|Release]" >&2
    exit 1
    ;;
esac
