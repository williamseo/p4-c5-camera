# Camera tuning (numbers measured on this board)

## Runtime: JPEG quality

`POST /api/set_camera_config` with `{"index":0,"image_format":0,"jpeg_quality":N}`
(the server accepts `text/plain` too, which avoids CORS preflight from a local viewer page).

Same 1080p scene, 6 s MJPEG samples:

| Quality | Frame size | fps | Bandwidth |
|---:|---:|---:|---:|
| 60 | 277 KB | 7.5 | 17.0 Mbps |
| 80 | 486 KB | 3.0 | 11.9 Mbps |
| 92 | 991 KB | 2.8 | 23.0 Mbps |

1080p30 needs ~70 KB/frame (~17 Mbps) — only achievable in low-detail scenes.
Scene detail matters more than quality: a textured room at q80 is ~500 KB/frame.

## Sensor modes (build time)

Set one `CONFIG_CAMERA_OV5647_MIPI_DEFAULT_FMT_*` in sdkconfig:

| Mode | Resolution | fps | Use |
|---|---|---|---|
| `RAW10_1920X1080_30FPS` | 1920×1080 | 30 | max detail |
| `RAW10_1280X960_BINNING_45FPS` | 1280×960 | 45 | **2×2 binning: better SNR, ~2× smaller frames** |
| `RAW8_800X1280_50FPS` | 800×1280 | 50 | portrait |
| `RAW8_800X800_50FPS` | 800×800 | 50 | square |
| `RAW8_800X640_50FPS` | 800×640 | 50 | lowest bandwidth |

## ISP tuning (`ov5647_tuned.json`)

Gain-keyed Bayer denoise (level 2–20) + softened sharpen above 8× gain:

| Gain | BF level |
|---:|---:|
| 1× | 7 |
| 4× | 10 |
| 8× | 14 |
| 16× | 18 |
| 32× | 20 |

Measured on a static scene: luma noise σ 3.07 → 0.95 (0–255 scale), detail proxy −12%.
Lower the baseline (`7 → 5`) if the image looks too soft; raise it if grain is visible.

Select it with:
```
CONFIG_CAMERA_OV5647_CUSTOMIZED_IPA_JSON_CONFIGURATION_FILE=y
CONFIG_CAMERA_OV5647_CUSTOMIZED_IPA_JSON_CONFIGURATION_FILE_PATH="main/ov5647_tuned.json"
```

## Wi-Fi

- Disable power save for latency: `esp_wifi_set_ps(WIFI_PS_NONE)` after connect
  (ping 118 ms → 6.7 ms avg).
- 5 GHz gives throughput, 2.4 GHz gives range through walls.
- Measured MJPEG: ~21.7 Mbps on 5 GHz.

## Resolution limits

- OV5647 die: 2592×1944 (5 MP)
- **P4 ISP max input: 1920×1080** (datasheet §4.2.1.2), so RAW→RGB is capped at 1080p
- Bypassing the ISP can receive >1080p, but there is no debayer path outside the ISP
