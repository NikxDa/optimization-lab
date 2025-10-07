#!/usr/bin/env bash
set -euo pipefail

build() {
  # Default to Debug build (with assertions enabled)
  local build_type="Debug"
  local extra_flags=()
  local opt_level=""

  for arg in "$@"; do
    case "$arg" in
      --release)
        # Release build with -O3 optimization and -march=native (see CMakeLists.txt)
        build_type="Release"
        ;;
      -O0|-O1|-O2|-O3|-Ofast)
        # Override optimization level
        # -O0: No optimization (for debugging)
        # -O1: Basic optimizations
        # -O2: Moderate optimizations (good balance)
        # -O3: Aggressive optimizations (default for Release)
        # -Ofast: -O3 + fast-math optimizations
        opt_level="$arg"
        ;;
      -h|--help)
        echo "Usage: $0 [--release] [-O0|-O1|-O2|-O3|-Ofast]"
        echo ""
        echo "Options:"
        echo "  --release       Build in Release mode (default: Debug)"
        echo "  -O0/-O1/-O2/-O3 Override optimization level"
        echo "  -Ofast          Enable fast-math optimizations"
        echo ""
        echo "Examples:"
        echo "  $0                 # Debug build with -g"
        echo "  $0 --release       # Release build with -O3 -march=native"
        echo "  $0 --release -O2   # Release build with -O2"
        return 0
        ;;
      *)
        echo "Unknown option: $arg" >&2
        echo "Usage: $0 [--release] [-O0|-O1|-O2|-O3|-Ofast]" >&2
        return 2
        ;;
    esac
  done

  # Add custom optimization level if specified
  if [[ -n "$opt_level" ]]; then
    extra_flags+=("-DCMAKE_CXX_FLAGS_RELEASE=-march=native $opt_level")
  fi

  # Create build directory based on build type (convert to lowercase)
  local build_dir="build/$(echo "$build_type" | tr '[:upper:]' '[:lower:]')"
  mkdir -p "$build_dir"
  cd "$build_dir"

  # Clean CMake cache and rebuild
  rm -f CMakeCache.txt
  cmake -DCMAKE_BUILD_TYPE="$build_type" "${extra_flags[@]}" ../..
  cmake --build . --clean-first
}

# Call when executed as a script
if [[ "${BASH_SOURCE[0]}" == "$0" ]]; then
  build "$@"
fi