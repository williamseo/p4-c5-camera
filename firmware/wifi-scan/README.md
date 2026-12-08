# wifi-scan

Minimal proof that Wi-Fi works through the C5 (no video stack).

```bash
idf.py set-target esp32p4
idf.py menuconfig      # Example Wi-Fi credentials -> SSID / password
idf.py -p /dev/ttyACM0 -b 460800 flash monitor
```

Expected:

```
I eh_sdio: Card init success, TRANSPORT_RX_ACTIVE
I eh_init_evt: slave chip id: 0x17 (esp32c5)
>>> GOT IP: 192.168.x.y  gw 192.168.x.1
>>> Wi-Fi OK (C5 over SDIO)
```

Then it prints a scan list every 10 s (2.4 GHz and 5 GHz APs).

Pinned dependencies: `esp_hosted == 3.1.0`, `esp_wifi_remote == 1.6.5`,
`CONFIG_SLAVE_IDF_TARGET_ESP32C5=y` in `sdkconfig.defaults`.
