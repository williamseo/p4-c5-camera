# p4-c5-camera

[English](README.md) · **한국어** · [中文](README.zh-CN.md)

**ESP32-P4 + ESP32-C5 (Waveshare ESP32-P4-NANO-WIFI6-DB): SDIO로 동작하는 Wi-Fi 6 + OV5647 1080p 카메라**, 그리고 거기까지 가는 데 필요했던 도구와 기록.

이 레포는 "모든 계층이 고장 난 것처럼 보였던" 브링업의 결과물입니다 (C5가 비어 있음, 호스트 라이브러리 불일치, 칩 타깃 불일치). 아래 내용은 **실제 하드웨어에서 검증**되었습니다.

## 검증된 호환 매트릭스

| 구성 | 버전 / 값 |
|---|---|
| 보드 | Waveshare **ESP32-P4-NANO-WIFI6-DB** (KIT-A) |
| 호스트 SoC | ESP32-P4, rev **v3.1**, 16MB flash, 32MB PSRAM |
| 무선 | ESP32-C5-MINI-1U, **SDIO** (slot 1, 4-bit, 40MHz) |
| ESP-IDF | **v5.5.6** (v5.4.x는 P4 rev v3.x 부팅 불가) |
| `espressif/esp_hosted` (호스트) | **3.1.0** (2.x 호스트는 이 보드에서 SDIO 초기화 실패) |
| `espressif/esp_wifi_remote` | **1.6.5** |
| C5 slave 펌웨어 | `network_adapter` **2.12.9** (`esp32-c5-slave-260623.bin`) |
| 카메라 | OV5647 (RPi Camera B), 1920×1080 RAW10, 2-lane MIPI-CSI |

측정값: Wi-Fi 스캔 12개 AP(5GHz 포함), 스트림 ~21.7 Mbps, ping 평균 5.6ms (power-save off 기준).

## 빠른 시작

```bash
# 0) ESP-IDF 5.5 (없을 때만)
./scripts/setup-idf.sh

# 1) C5 UART 배선 (점퍼 3선) — docs/HARDWARE.md 참고
#    C5_U0TXD->GPIO20, C5_U0RXD->GPIO21, C5_BOOT->GPIO22

# 2) C5 slave 펌웨어를 P4에서 플래싱 (최초 1회)
./scripts/fetch-c5-firmware.sh
cd firmware/c5-flasher && idf.py set-target esp32p4 && idf.py -p /dev/ttyACM0 flash
#    로그에 target chip id: 6 (ESP32-C5) ... >>> C5 FLASH OK <<< 확인

# 3) 카메라 웹서버 빌드 (Waveshare 예제 + 이 레포 설정)
#    configs/video-server/README.md 참고
```

이후 P4가 부팅하면 SDIO로 C5와 링크, Wi-Fi 접속, HTTP 서빙:
`http://<board-ip>/` (UI), `:81/stream` (MJPEG), `/api/capture_image?source=0` (JPEG).

## 구성

| 경로 | 내용 |
|---|---|
| `firmware/c5-flasher/` | P4가 UART로 C5를 플래싱 (esp-serial-flasher, MD5 검증) |
| `firmware/c5-bridge/` | P4 ⇄ C5 UART 브리지 (C5 부트로그 확인) |
| `firmware/wifi-scan/` | 최소 Wi-Fi 스캔/접속 (비디오 스택 없음) |
| `configs/video-server/` | sdkconfig + ISP 튜닝 JSON + 전력절약 패치 |
| `docs/TROUBLESHOOTING.md` | **SDIO가 죽어 보이는 8가지 함정** (먼저 읽기) |
| `docs/HARDWARE.md` | 배선, 핀맵, 전원, 안테나 |
| `docs/RESOURCES.md` | 벤더/업스트림 링크 모음 (회로도, 데이터시트, 컴포넌트, RPi DSI 드라이버) |
| `docs/TUNING.md` | JPEG 품질/해상도/ISP 디노이즈 수치 |

## 이 레포가 필요한 이유

이 보드는 Wi-Fi가 "지원 안 되는 것처럼" 보이는 상태로 출하됩니다: C5가 비어 있을 수 있고, 벤더 공장 이미지는 C6 코프로세서를 타깃하며, 가장 흔한 호스트 라이브러리 버전은 SDIO를 올리지 못합니다. 이 모든 것이 한곳에 문서화되어 있지 않습니다. 이 레포가 그곳입니다.

## 라이선스

Apache-2.0. 서드파티 고지는 `LICENSE` 참고. C5 slave 바이너리는 재배포하지 않습니다.
