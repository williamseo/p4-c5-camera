# The 8 traps (why SDIO looks dead)

All of these were hit for real. Check them in order.

## 1. The C5 may ship blank

The NANO-WIFI6-DB does **not** guarantee a pre-flashed C5. A blank C5 runs only its ROM: it answers UART but never enumerates on SDIO.

**Check:** wire the C5 UART (docs/HARDWARE.md), run `firmware/c5-bridge`, reset the board.
A running slave prints `ESP-Hosted-MCU Slave FW version :: 2.12.9` / `Transport used :: SDIO only`.
A blank one prints `invalid header` or nothing after the ROM banner.

**Fix:** `firmware/c5-flasher` writes the vendor slave image at `0x0` over UART (MD5-verified).

## 2. `esp_hosted` 2.x host does not bring SDIO up here

With `esp_hosted` 2.12.9 on IDF 5.5 the host logs `sdmmc_init_ocr: send_op_cond (1) returned 0x107` forever, even with a healthy slave.

**Fix:** use `espressif/esp_hosted` **3.1.0** (as `configs/video-server/sdkconfig.defaults` does). The 3.x host enumerates the same slave immediately.

## 3. The host expects a C6

Default `esp_wifi_remote` + `esp_hosted` config targets **C6** (`0x0d`). With a C5 attached you get:

```
I eh_init_evt: slave chip id: 0x17 (esp32c5)
E eh_init_evt: chip mismatch: expect=0x0d got=0x17
```

**Fix:** `CONFIG_SLAVE_IDF_TARGET_ESP32C5=y` (this also sets `CONFIG_ESP_HOSTED_CP_TARGET_ESP32C5=y`).

## 4. The vendor "factory" image targets C6

`config/wifi-eth-16.defaults` from the Waveshare platform repo is built with `SLAVE_IDF_TARGET_ESP32C6`; on a C5 board you get the same mismatch. Also, factory images are built for a 10.1" panel and abort (`ESP_ERROR_CHECK` → reboot loop) when no display is attached.

**Fix:** don't use it for Wi-Fi bring-up; build your own or use this repo's config.

## 5. `C5_BOOT` floating = download mode

If `C5_BOOT` (GPIO22 jumper) floats low, the C5 stays in UART download mode and never starts the slave app.

**Fix:** drive GPIO22 HIGH before resetting the C5 (both `c5-flasher` and `c5-bridge` do this).

## 6. IDF 5.4.x cannot boot P4 rev v3.x

On rev 3.1 silicon, an IDF 5.4.4 build hangs at `pmu_param: hp_cali_dbias` and reboots via the LP watchdog.

**Fix:** ESP-IDF **5.5+** (5.5.6 verified). Also:
```
CONFIG_ESP32P4_SELECTS_REV_LESS_V3=n
CONFIG_ESP32P4_REV_MIN_300=y
```

## 7. Bootloader too big for the default partition-table offset

`Error: Bootloader binary size 0x60f0 is too large for partition table offset 0x8000`.

**Fix:** `CONFIG_BOOTLOADER_LOG_LEVEL_WARN=y` (`=2`) or move the partition table.

## 8. Reset polarity of C5 EN

`C5_CHIP_PU` is **active-low reset / high enable**. In `esp_hosted` 3.x the default reset handling works; in 2.x you had to flip `CONFIG_ESP_HOSTED_RESET_GPIO_ACTIVE_LOW`.

## Quick diagnosis ladder

1. `c5-bridge` → does the C5 print its app banner? (chip alive + firmware)
2. `idf.py monitor` on the host → `Card init success`? (`eh_sdio`)
3. `slave chip id: 0x17` but `chip mismatch` → trap 3
4. `send_op_cond ... 0x107` with a running slave → trap 2 (host version)
5. All good but no IP → check SSID/password and `WIFI_PS_NONE`
