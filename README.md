# p4-c5-camera

**English** · [한국어](README.ko.md) · [中文](README.zh-CN.md)

**ESP32-P4 + ESP32-C5 (Waveshare ESP32-P4-NANO-WIFI6-DB): working Wi-Fi 6 + OV5647 1080p camera over SDIO** — plus the tooling and notes that were needed to get there.

This repo is the distilled result of a bring-up where the board *looked* broken at every layer (blank C5, host-library mismatch, chip-target mismatch). Everything below is verified on real hardware.

## Verified compatibility matrix

| Component | Version / value |
|---|---|
| Board | Waveshare **ESP32-P4-NANO-WIFI6-DB** (KIT-A) |
| Host SoC | ESP32-P4, rev **v3.1**, 16 MB flash, 32 MB PSRAM |
| Radio | ESP32-C5-MINI-1U over **SDIO** (slot 1, 4-bit, 40 MHz) |
| ESP-IDF | **v5.5.6** (v5.4.x cannot boot P4 rev v3.x) |
| `espressif/esp_hosted` (host) | **3.1.0** (2.x host fails SDIO init here) |
| `espressif/esp_wifi_remote` | **1.6.5** |
| C5 slave firmware | `network_adapter` **2.12.9** (`esp32-c5-slave-260623.bin`, sha256 `fbbd4ad0…f58733`) |
| Camera | OV5647 (RPi Camera B), 1920×1080 RAW10, 2-lane MIPI-CSI |

Measured: Wi-Fi scan 12 APs (incl. 5 GHz), stream ~21.7 Mbps, ping 5.6 ms avg with power-save off.

## Quick start

```bash
# 0) ESP-IDF 5.5 (if you don't have it)
./scripts/setup-idf.sh

# 1) Wire the C5 UART (3 jumpers) — see docs/HARDWARE.md
#    C5_U0TXD->GPIO20, C5_U0RXD->GPIO21, C5_BOOT->GPIO22

# 2) Flash the C5 slave firmware from the P4 (one time)
./scripts/fetch-c5-firmware.sh
cd firmware/c5-flasher && idf.py set-target esp32p4 && idf.py -p /dev/ttyACM0 flash
#    log must show: target chip id: 6 (ESP32-C5) ... >>> C5 FLASH OK <<<

# 3) Build the camera web server (Waveshare example + our config)
#    Follow configs/video-server/README.md
```

After that the P4 boots, links to the C5 over SDIO, joins Wi-Fi and serves:
`http://<board-ip>/` (UI), `:81/stream` (MJPEG), `/api/capture_image?source=0` (JPEG).

## What's inside

| Path | What |
|---|---|
| `firmware/c5-flasher/` | P4 app that flashes the C5 over UART (esp-serial-flasher, MD5-verified) |
| `firmware/c5-bridge/` | P4 ⇄ C5 UART bridge (dumps the C5 boot log, useful for diagnosis) |
| `firmware/wifi-scan/` | Minimal Wi-Fi scanner over the C5 (no video stack) |
| `configs/video-server/` | sdkconfig + ISP tuning JSON + patch for the camera web server |
| `docs/TROUBLESHOOTING.md` | **The 8 traps** that make SDIO look dead (read this first) |
| `docs/HARDWARE.md` | Wiring, pin map, power, antenna |
| `docs/RESOURCES.md` | curated vendor/upstream links (schematic, datasheet, components, RPi DSI driver) |
| `docs/TUNING.md` | JPEG quality / resolution / ISP denoise trade-offs with numbers |

## Why this repo exists

The board ships in a state where Wi-Fi *appears* unsupported: the C5 may be blank, the vendor factory image targets a C6 co-processor, and the most obvious host-library version fails to bring SDIO up. None of those are documented in one place. This repo is that place.

## License

Apache-2.0. Third-party notices in `LICENSE`. The C5 slave binary is not redistributed.
