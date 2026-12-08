/*
 * P4 <-> C5 UART bridge
 *   C5_U0TXD  --> P4 GPIO20 (UART1 RX)
 *   C5_U0RXD  <-- P4 GPIO21 (UART1 TX)
 *   C5 EN     <-  P4 GPIO54 (active low reset, high = enable)
 *
 * Everything the C5 prints on its UART0 is forwarded to the P4 console.
 * Bytes typed on the P4 console are forwarded to the C5, so this can also
 * drive esptool/esp_serial_flasher style protocols by hand later.
 */
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"

#define C5_EN_GPIO     54
#define C5_UART_PORT   UART_NUM_1
#define C5_UART_TX     21   /* P4 TX  -> C5_U0RXD */
#define C5_UART_RX     20   /* P4 RX  <- C5_U0TXD */

static const char *TAG = "P4BRIDGE";

static void c5_reset(void)
{
    /* C5_BOOT strap on GPIO22 must be HIGH so the C5 boots its flash app */
    gpio_config_t boot = {
        .pin_bit_mask = 1ULL << 22,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&boot);
    gpio_set_level(22, 1);

    gpio_config_t io = {
        .pin_bit_mask = 1ULL << C5_EN_GPIO,
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io);
    gpio_set_level(C5_EN_GPIO, 0);      /* hold in reset */
    vTaskDelay(pdMS_TO_TICKS(200));
    gpio_set_level(C5_EN_GPIO, 1);      /* release -> C5 boots */
}

void app_main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);

    const uart_config_t cfg = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };
    ESP_ERROR_CHECK(uart_driver_install(C5_UART_PORT, 4096, 4096, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(C5_UART_PORT, &cfg));
    ESP_ERROR_CHECK(uart_set_pin(C5_UART_PORT, C5_UART_TX, C5_UART_RX,
                                 UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));

    printf("\n=== P4 <-> C5 UART BRIDGE ===\n");
    printf("C5 TX -> GPIO20, C5 RX -> GPIO21, C5 EN -> GPIO54\n");
    printf("resetting C5 now, watching its UART...\n\n");
    c5_reset();

    uint8_t buf[512];
    while (1) {
        int n = uart_read_bytes(C5_UART_PORT, buf, sizeof(buf), pdMS_TO_TICKS(100));
        if (n > 0) {
            fwrite(buf, 1, n, stdout);
            fflush(stdout);
        }
        int c = fgetc(stdin);
        if (c != EOF && c >= 0) {
            uint8_t b = (uint8_t)c;
            uart_write_bytes(C5_UART_PORT, &b, 1);
        }
    }
}
