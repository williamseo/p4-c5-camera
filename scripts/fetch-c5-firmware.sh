#!/usr/bin/env bash
# Fetch the Waveshare C5 slave firmware (network_adapter 2.12.9) into c5-flasher/main/.
set -euo pipefail
cd "$(dirname "$0")/.."
URL="https://raw.githubusercontent.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/main/firmware/ESP32-C5/esp32-c5-slave-260623.bin"
OUT="firmware/c5-flasher/main/c5slave.bin"
mkdir -p "$(dirname "$OUT")"
if [ ! -f "$OUT" ]; then
  curl -fsSL -o "$OUT" "$URL"
fi
ls -l "$OUT"
echo "sha256: $(sha256sum "$OUT" | cut -d' ' -f1)"
