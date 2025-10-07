#!/usr/bin/env bash
set -euo pipefail

build() {
  local build_type="Debug"
  local extra_flags=()

  for arg in "$@"; do
    case "$arg" in
      --release) build_type="Release" ;;
      -h|--help)
        echo "Usage: $0 [--release]"
        return 0
        ;;
      *)
        echo "Unknown option: $arg" >&2
        echo "Usage: $0 [--release]" >&2
        return 2
        ;;
    esac
  done

  local build_dir="build/${build_type,,}"
  mkdir -p "$build_dir"
  cd "$build_dir"

  rm -f CMakeCache.txt
  cmake -DCMAKE_BUILD_TYPE="$build_type" "${extra_flags[@]}" ../..
  cmake --build . --clean-first
}

# Call when executed as a script
if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
  build "$@"
fi