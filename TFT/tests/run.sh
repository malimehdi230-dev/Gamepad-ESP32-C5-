#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
for name in arcade playthrough; do
  "${CXX:-c++}" -std=c++17 -Wall -Wextra -O1 -g ${EXTRA_FLAGS:-} -I ESP32-C5/PixelTFT "tests/$name.cpp" -o "$out/$name"
  "$out/$name"
done
