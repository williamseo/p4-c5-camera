# Camera web server (Waveshare example + our config)

Uses the vendor example rather than vendoring its whole tree (frontend assets, esp_video, …).

```bash
git clone --depth 1 https://github.com/waveshareteam/ESP32-P4-NANO-WIFI6-DB.git
cd ESP32-P4-NANO-WIFI6-DB/examples/esp_idf/09_simple_video_server

# 1) our settings (edit SSID / password first)
cat ../../../../p4-c5-camera/configs/video-server/sdkconfig.append >> sdkconfig.defaults

# 2) ISP tuning
cp ../../../../p4-c5-camera/configs/video-server/ov5647_tuned.json main/

# 3) power-save off (lower latency)
git apply ../../../../p4-c5-camera/configs/video-server/esp_wifi_ps.patch

# 4) build & flash
idf.py set-target esp32p4
idf.py -p /dev/ttyACM0 -b 460800 flash
```

Expected boot log:

```
I eh_sdio: Card init success, TRANSPORT_RX_ACTIVE
I eh_init_evt: slave chip id: 0x17 (esp32c5)
I example_connect: Got IPv4 event: ... 192.168.x.y
I example: video0: width=1920 height=1080 format=RGBP
I example: Camera web server starts
```

Endpoints: `/` UI, `:81/stream` MJPEG, `/api/get_camera_info`,
`/api/capture_image?source=0`, `/api/set_camera_config` (jpeg_quality).

## Dependencies that matter

| Component | Version |
|---|---|
| `espressif/esp_hosted` | 3.1.0 (2.x fails SDIO here) |
| `espressif/esp_wifi_remote` | 1.6.5 |
| C5 slave | 2.12.9 (`esp32-c5-slave-260623.bin`) |

The example resolves these through `esp_wifi_remote`; check `dependencies.lock`
(`version: 3.1.0` for esp_hosted) after the first configure.
