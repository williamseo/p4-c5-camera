# c5-flasher

Flashes the ESP32-C5 slave firmware from the ESP32-P4 over UART.

## Wiring (3 jumpers)

C5_U0TXD→GPIO20, C5_U0RXD→GPIO21, C5_BOOT→GPIO22 (C5 EN is already GPIO54).

## Steps

```bash
./scripts/fetch-c5-firmware.sh          # downloads main/c5slave.bin (1.3 MB)
idf.py set-target esp32p4
idf.py -p /dev/ttyACM0 -b 460800 flash
idf.py -p /dev/ttyACM0 monitor
```

Healthy log:

```
image: 1348128 bytes
connect: 0
target chip id: 6 (6 = ESP32-C5)
flash start: 0
  10% ... 100%
flash finish: 0
>>> C5 FLASH OK (0x0, 460800 baud, md5 verified) <<<
```

`connect` or `write failed` errors → check the three jumpers, and that `C5_BOOT` is really GPIO22.

## Notes

- The image is written at `0x0` (merged image).
- `esp-serial-flasher 2.1.0`; writes are 4 KB blocks (must equal `cfg.block_size`).
