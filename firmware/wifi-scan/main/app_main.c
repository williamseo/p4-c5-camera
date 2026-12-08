#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#include "sdkconfig.h"

#define GOT_IP_BIT BIT0
static EventGroupHandle_t s_eg;

static void on_wifi(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        wifi_event_sta_disconnected_t *d = data;
        printf("Wi-Fi disconnected (reason %d), retrying...\n", d ? d->reason : -1);
        vTaskDelay(pdMS_TO_TICKS(1000));
        esp_wifi_connect();
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        ip_event_got_ip_t *e = data;
        printf(">>> GOT IP: " IPSTR "  gw " IPSTR "\n",
               IP2STR(&e->ip_info.ip), IP2STR(&e->ip_info.gw));
        xEventGroupSetBits(s_eg, GOT_IP_BIT);
    }
}

void app_main(void)
{
    s_eg = xEventGroupCreate();
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi, NULL));

    wifi_config_t wc = {0};
    strncpy((char *)wc.sta.ssid, CONFIG_P4WIFI_SSID, sizeof(wc.sta.ssid) - 1);
    strncpy((char *)wc.sta.password, CONFIG_P4WIFI_PASS, sizeof(wc.sta.password) - 1);
    wc.sta.sae_pwe_h2e = WPA3_SAE_PWE_BOTH;

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wc));
    ESP_ERROR_CHECK(esp_wifi_start());
    esp_wifi_set_ps(WIFI_PS_NONE);
    printf("Connecting to '%s' ...\n", CONFIG_P4WIFI_SSID);

    if (xEventGroupWaitBits(s_eg, GOT_IP_BIT, pdFALSE, pdTRUE, pdMS_TO_TICKS(30000)) & GOT_IP_BIT) {
        printf(">>> Wi-Fi OK (C5 over SDIO)\n");
    } else {
        printf(">>> no IP within 30 s\n");
    }

    while (1) {
        wifi_scan_config_t sc = { .show_hidden = true };
        if (esp_wifi_scan_start(&sc, true) == ESP_OK) {
            uint16_t n = 0;
            esp_wifi_scan_get_ap_num(&n);
            wifi_ap_record_t *aps = calloc(n ? n : 1, sizeof(wifi_ap_record_t));
            esp_wifi_scan_get_ap_records(&n, aps);
            printf("\n=== SCAN: %u AP(s) ===\n", n);
            for (int i = 0; i < n; i++)
                printf("%2d) ch%-3u %4d dBm  %s\n", i + 1, aps[i].primary,
                       aps[i].rssi, (char *)aps[i].ssid);
            free(aps);
        }
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}
