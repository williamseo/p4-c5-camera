# Hardware

## Board

Waveshare **ESP32-P4-NANO-WIFI6-DB** (KIT-A: board + RPi Camera B (OV5647) + 8Ω speaker + FFC 15-pin cable).

- ESP32-P4NRW32X: P4 rev **v3.1**, 16 MB NOR flash, 32 MB PSRAM
- ESP32-C5-MINI-1U: Wi-Fi 6 dual-band + BLE, connected to the P4 over **SDIO**
- USB Type-C: CH343P → P4 UART0 (GPIO37/38) — this is the only host serial port
- Ethernet: IP101GRI (RMII), 100 Mbps
- Camera: MIPI-CSI 2-lane, 15-pin FPC (RPi-style), SCCB on GPIO7/8
- Expansion: 2 × 2×13 headers

## P4 ↔ C5 SDIO wiring (fixed on the board)

| Signal | P4 | C5 |
|---|---|---|
| SDIO CLK | GPIO18 | GPIO9 |
| SDIO CMD | GPIO19 | GPIO10 |
| SDIO D0..D3 | GPIO14/15/16/17 | GPIO8/7/14/13 |
| C5 EN (reset, active-low) | GPIO54 | CHIP_PU |

This mapping was verified electrically (the C5 drives its pins one by one and the P4 reads them). The vendor docs agree.

## C5 UART wiring (only needed to flash / diagnose the C5)

Solder-free: three female-female dupont wires on the right 2×13 header.

| C5 pin | P4 GPIO | Purpose |
|---|---|---|
| `C5_U0TXD` | **GPIO20** | C5 → P4 (log / responses) |
| `C5_U0RXD` | **GPIO21** | P4 → C5 (commands) |
| `C5_BOOT` | **GPIO22** | download-mode strap (must be HIGH to boot the app) |

`C5 EN` is already wired to GPIO54, so no jumper is needed for reset.

Power the board off before connecting. Do not touch 5 V / 3V3 pins.

## Camera

- OV5647, MIPI-CSI 15-pin FPC, **contacts facing the PCB** (blue stiffener up) on both ends.
- SCCB on GPIO7/8 (shared I2C bus), sensor 7-bit address `0x36`.
- XCLK / RESET are **not routed** on this board; the module free-runs (no P4-side XCLK to configure).

## Antenna

The C5 uses an IPEX/u.FL external antenna. For 5 GHz, make sure the FPC antenna from the kit is attached.
