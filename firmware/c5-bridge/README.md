# c5-bridge

Transparent UART relay between the P4 console and the C5 UART, with the C5 EN/BOOT
lines driven correctly. Use it to see what the C5 actually does.

- C5 TX → GPIO20 (UART1 RX), C5 RX → GPIO21 (UART1 TX)
- GPIO54 = C5 EN (drives reset), GPIO22 = C5 BOOT (held HIGH)

A healthy slave prints:

```
ESP-ROM:esp32c5-...
I (485) co-pro-main: ESP-Hosted-MCU Slave FW version :: 2.12.9
I (494) co-pro-main: Transport used :: SDIO only
I (509) SDIO_SLAVE: Using SDIO interface
```

`invalid header: 0xffffffff` → the C5 is blank, flash it with `c5-flasher`.
