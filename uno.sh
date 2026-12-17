#!/usr/bin/env bash
# Сборка в отдельной копии библиотеки, без правки Arduino IDE.
set -eu
cd "$(dirname "$0")"
D=$(mktemp -d)
trap 'rm -rf "$D"' EXIT
git clone -q --depth 1 https://github.com/feilipu/Arduino_FreeRTOS_Library.git "$D/FreeRTOS"
git -C "$D/FreeRTOS" rev-parse HEAD
sed -i -E 's/^(#define configSUPPORT_STATIC_ALLOCATION +)0/\11/' "$D/FreeRTOS/src/FreeRTOSConfig.h"
grep -E '^#define configSUPPORT_STATIC_ALLOCATION +1' "$D/FreeRTOS/src/FreeRTOSConfig.h"
for sketch in Lab??; do
  modes="0 1"
  case $sketch in
    Lab03) modes="0 1 2 3";;
    Lab06|Lab07|Lab08) modes="0";;
  esac
  for m in $modes; do
    arduino-cli compile --fqbn arduino:avr:uno --library "$D/FreeRTOS" \
      --build-property "compiler.cpp.extra_flags=-DMODE=$m" \
      --output-dir "build/$sketch-$m" "$sketch"
  done
done
