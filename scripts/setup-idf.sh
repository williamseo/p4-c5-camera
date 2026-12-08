#!/usr/bin/env bash
# Clone ESP-IDF v5.5 and install the esp32p4 toolchain (skips if present).
set -euo pipefail
IDF_DIR="${IDF_DIR:-$HOME/esp/esp-idf-5.5}"
if [ ! -d "$IDF_DIR" ]; then
  git clone --depth 1 -b release/v5.5 https://github.com/espressif/esp-idf.git "$IDF_DIR"
  git -C "$IDF_DIR" submodule update --init --depth 1 --recursive
fi
"$IDF_DIR/install.sh" esp32p4
echo "Done. Run: . $IDF_DIR/export.sh"
