#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp32_port.h"
#include "esp_loader.h"

/* Wiring (board headers):
 *   C5_U0TXD -> P4 GPIO20  (this port's RX)
 *   C5_U0RXD -> P4 GPIO21  (this port's TX)
 *   C5_BOOT  -> P4 GPIO22  (download-mode strap)
 *   C5 EN is already P4 GPIO54 (active-low reset)
 */
#define C5_UART_PORT UART_NUM_1
#define C5_RX_PIN    20
#define C5_TX_PIN    21
#define C5_EN_PIN    54
#define C5_BOOT_PIN  22

extern const uint8_t c5slave_bin_start[] asm("_binary_c5slave_bin_start");
extern const uint8_t c5slave_bin_end[] asm("_binary_c5slave_bin_end");

void app_main(void)
{
    size_t size = (size_t)(c5slave_bin_end - c5slave_bin_start);
    printf("\n=== C5 UART FLASHER (ESP32-P4 as host) ===\n");
    printf("image: %u bytes\n", (unsigned)size);

    esp32_port_t port = {
        .port.ops    = &esp32_uart_ops,
        .baud_rate   = 115200,
        .uart_port   = C5_UART_PORT,
        .uart_rx_pin = C5_RX_PIN,
        .uart_tx_pin = C5_TX_PIN,
        .reset_pin   = C5_EN_PIN,
        .boot_pin    = C5_BOOT_PIN,
    };

    esp_loader_t loader;
    esp_loader_error_t err = esp_loader_init_serial(&loader, &port.port);
    if (err != ESP_LOADER_SUCCESS) {
        printf("init: %d\n", (int)err);
        return;
    }

    esp_loader_connect_args_t args = ESP_LOADER_CONNECT_DEFAULT();
    args.trials = 20;
    err = esp_loader_connect(&loader, &args);
    printf("connect: %d\n", (int)err);
    if (err != ESP_LOADER_SUCCESS) {
        printf(">>> C5 NOT RESPONDING (check jumpers) <<<\n");
        while (1) vTaskDelay(pdMS_TO_TICKS(5000));
    }

    target_chip_t chip = esp_loader_get_target(&loader);
    printf("target chip id: %d (6 = ESP32-C5)\n", (int)chip);

    esp_loader_error_t berr = esp_loader_change_transmission_rate(&loader, 460800);
    printf("baud change: %d\n", (int)berr);

    esp_loader_flash_cfg_t cfg = {
        .offset      = 0,
        .image_size  = (uint32_t)size,
        .block_size  = 4096,
        .skip_verify = false,
    };

    err = esp_loader_flash_start(&loader, &cfg);
    printf("flash start: %d\n", (int)err);

    if (err == ESP_LOADER_SUCCESS) {
        uint32_t off = 0;
        uint32_t last_pct = 0;
        while (off < size) {
            uint32_t n = (size - off > 4096) ? 4096 : (uint32_t)(size - off);
            err = esp_loader_flash_write(&loader, &cfg, c5slave_bin_start + off, n);
            if (err != ESP_LOADER_SUCCESS) {
                printf("write failed @0x%x: %d\n", (unsigned)off, (int)err);
                break;
            }
            off += n;
            uint32_t pct = (uint32_t)((uint64_t)off * 100 / size);
            if (pct / 10 != last_pct / 10) {
                printf("  %u%%\n", (unsigned)pct);
                last_pct = pct;
            }
        }
        if (err == ESP_LOADER_SUCCESS) {
            err = esp_loader_flash_finish(&loader, &cfg);
            printf("flash finish: %d\n", (int)err);
        }
    }

    if (err == ESP_LOADER_SUCCESS) {
        printf(">>> C5 FLASH OK (0x0, 460800 baud, md5 verified) <<<\n");
    } else {
        printf(">>> C5 FLASH FAILED <<<\n");
    }

    esp_loader_reset_target(&loader);
    while (1) vTaskDelay(pdMS_TO_TICKS(5000));
}
