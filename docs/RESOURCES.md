# Resources (curated)

Vendor and upstream links are the **source of truth**. We link instead of vendoring
because schematics/datasheets/binaries are large, versioned, and not ours to
redistribute. Each entry says *when you need it*.

## Board — Waveshare ESP32-P4-NANO-WIFI6-DB

| Resource | Why you need it |
|---|---|
| [Product docs](https://docs.waveshare.com/ESP32-P4-NANO-WIFI6-DB) | pin map, peripherals, GPIO allocation |
| [Resources & documents](https://docs.waveshare.com/ESP32-P4-NANO-WIFI6-DB/Resources-And-Documents) | index of everything below |
| [Schematic (PDF)](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB/blob/main/hardware/schematics/ESP32-P4-NANO-WIFI6-DB.pdf) | verify SDIO/UART/DSI routing yourself |
| [FAQ](https://docs.waveshare.com/ESP32-P4-NANO-WIFI6-DB/FAQ) | chip revision, camera limits, PoE kits |
| [Firmware flashing](https://docs.waveshare.com/ESP32-P4-NANO-WIFI6-DB/Firmware-Flashing) | factory restore procedure |
| [Board repo](https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB) | BSP, examples, **C5 slave binary**, factory images |
| [Platform repo](https://github.com/waveshareteam/ESP32-P4-Platform) | unified examples, factory source, revision profiles |
| [Platform: P4+C6 hosted Wi-Fi](https://github.com/waveshareteam/ESP32-P4-Platform/blob/main/docs/P4_C6_HOSTED_WIFI.md) | version lanes + acceptance checklist (C6-centric; the C5 rules are the same) |
| [Platform: revision config](https://github.com/waveshareteam/ESP32-P4-Platform/blob/main/docs/ESP32P4_REVISION_CONFIG.md) | `rev3_x` vs `rev1_3` profiles |

## Silicon — Espressif

| Resource | Why you need it |
|---|---|
| [ESP32-P4 datasheet](https://documentation.espressif.com/esp32-p4_datasheet_en.pdf) | ISP max **1920×1080**, MIPI-CSI 2-lane × 1.5 Gbps, CSI is dedicated pins 42–48 |
| [ESP32-P4 TRM](https://documentation.espressif.com/esp32-p4_technical_reference_manual_en.pdf) | ISP/SDMMC/MIPI registers |
| [ESP-IDF ISP guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32p4/api-reference/peripherals/isp.html) | IPA/ISP pipeline |
| [ESP-IDF LCD/DSI guide](https://docs.espressif.com/projects/esp-idf/en/stable/esp32p4/api-reference/peripherals/lcd/index.html) | DSI lane limits, PHY LDO |
| [ESP32-C5 datasheet](https://documentation.espressif.com/esp32-c5_datasheet_en.pdf) | SDIO slave pins, Wi-Fi 6 dual-band |
| [Flash Download Tool](https://dl.espressif.com/public/flash_download_tool.zip) | GUI flashing on Windows |

## Components used here (pin these versions)

| Component | Link | Note |
|---|---|---|
| `esp_hosted` **3.1.0** | [registry](https://components.espressif.com/components/espressif/esp_hosted) · [repo](https://github.com/espressif/esp-hosted-mcu) | 2.x host fails SDIO on this board — see TROUBLESHOOTING #2 |
| `esp_wifi_remote` **1.6.5** | [repo](https://github.com/espressif/esp-wifi-remote) | selects the co-processor target |
| `esp-serial-flasher` **2.1.0** | [repo](https://github.com/espressif/esp-serial-flasher) | P4→C5 UART flashing |
| `esp_video` / `esp_cam_sensor` / `esp_ipa` | [repo](https://github.com/espressif/esp-video-components) | V4L2 camera + ISP tuning |
| `esp_lcd_ili9881c`, `esp_lcd_jd9365` | registry | DSI panels (incl. RPi Touch Display 2 7″ class) |
| `esp_lcd_touch_ft5x06`, `esp_lcd_touch_gt911` | registry | touch controllers |
| `kurozz/esp_lcd_rpi_dsi` | [registry](https://components.espressif.com/components/kurozz/esp_lcd_rpi_dsi) | **Raspberry Pi 7″ v1 (800×480, TC358762)** on P4 |

## Tools

- [esptool](https://github.com/espressif/esptool) — `esptool --chip esp32p4 ...`
- [Waveshare ESP-IDF guide](https://docs.waveshare.com/ESP32-P4-NANO-WIFI6-DB/ESP-IDF)
- `idf.py` from ESP-IDF 5.5 (see `scripts/setup-idf.sh`)

## Community

- [0015/a3d](https://github.com/0015/a3d) — 3D renderer on ESP32-P4
- [GrayTheZebra/RPiDSIDisplay](https://github.com/GrayTheZebra/RPiDSIDisplay) — Arduino driver for the RPi 800×480 DSI display

## Cross-references in this repo

- [`docs/HARDWARE.md`](HARDWARE.md) — wiring and pin map
- [`docs/TROUBLESHOOTING.md`](TROUBLESHOOTING.md) — the 8 traps
- [`docs/TUNING.md`](TUNING.md) — quality/ISP numbers
