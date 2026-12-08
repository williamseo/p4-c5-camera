# p4-c5-camera

[English](README.md) · [한국어](README.ko.md) · **中文**

**ESP32-P4 + ESP32-C5（Waveshare ESP32-P4-NANO-WIFI6-DB）：通过 SDIO 实现的 Wi-Fi 6 + OV5647 1080p 摄像头**，以及达成它所需的工具与记录。

本仓库是一次"每一层看起来都坏了"的调试结果（C5 为空、主机库不匹配、芯片目标不匹配）。以下内容均在**真实硬件**上验证。

## 已验证的兼容矩阵

| 组件 | 版本 / 值 |
|---|---|
| 开发板 | Waveshare **ESP32-P4-NANO-WIFI6-DB**（KIT-A） |
| 主机 SoC | ESP32-P4，rev **v3.1**，16 MB flash，32 MB PSRAM |
| 无线 | ESP32-C5-MINI-1U，**SDIO**（slot 1，4-bit，40 MHz） |
| ESP-IDF | **v5.5.6**（v5.4.x 无法在 P4 rev v3.x 上启动） |
| `espressif/esp_hosted`（主机） | **3.1.0**（2.x 主机在此板 SDIO 初始化失败） |
| `espressif/esp_wifi_remote` | **1.6.5** |
| C5 从机固件 | `network_adapter` **2.12.9**（`esp32-c5-slave-260623.bin`） |
| 摄像头 | OV5647（RPi Camera B），1920×1080 RAW10，2-lane MIPI-CSI |

实测：Wi-Fi 扫描到 12 个 AP（含 5 GHz），码流约 21.7 Mbps，ping 平均 5.6 ms（关闭省电模式）。

## 快速开始

```bash
# 0) ESP-IDF 5.5（若尚未安装）
./scripts/setup-idf.sh

# 1) 连接 C5 UART（3 根杜邦线）— 见 docs/HARDWARE.md
#    C5_U0TXD->GPIO20, C5_U0RXD->GPIO21, C5_BOOT->GPIO22

# 2) 用 P4 烧录 C5 从机固件（仅一次）
./scripts/fetch-c5-firmware.sh
cd firmware/c5-flasher && idf.py set-target esp32p4 && idf.py -p /dev/ttyACM0 flash
#    日志应出现：target chip id: 6 (ESP32-C5) ... >>> C5 FLASH OK <<<

# 3) 构建摄像头 Web 服务器（Waveshare 示例 + 本仓库配置）
#    见 configs/video-server/README.md
```

启动后：SDIO 链路 → 连接 Wi-Fi → 提供 HTTP 服务：
`http://<board-ip>/`（界面）、`:81/stream`（MJPEG）、`/api/capture_image?source=0`（JPEG）。

## 目录

| 路径 | 内容 |
|---|---|
| `firmware/c5-flasher/` | P4 通过 UART 烧录 C5（esp-serial-flasher，MD5 校验） |
| `firmware/c5-bridge/` | P4 ⇄ C5 UART 桥（查看 C5 启动日志） |
| `firmware/wifi-scan/` | 最小 Wi-Fi 扫描/连接（无视频栈） |
| `configs/video-server/` | sdkconfig + ISP 调优 JSON + 省电关闭补丁 |
| `docs/TROUBLESHOOTING.md` | **让 SDIO 看起来"死了"的 8 个陷阱**（先读这个） |
| `docs/HARDWARE.md` | 接线、引脚图、供电、天线 |
| `docs/RESOURCES.md` | 厂商/上游链接汇总（原理图、数据手册、组件、RPi DSI 驱动） |
| `docs/TUNING.md` | JPEG 质量/分辨率/ISP 降噪的实测数据 |

## 为什么需要这个仓库

这块板出厂时 Wi-Fi 看起来"不支持"：C5 可能为空、厂商出厂镜像针对 C6 协处理器、最常见的宿主库版本无法拉起 SDIO。这些都没有集中文档。本仓库就是那个地方。

## 许可证

Apache-2.0，第三方声明见 `LICENSE`。不重新分发 C5 从机固件二进制。
