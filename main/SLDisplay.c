#include "esp_event.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "lcd.h"
#include "nvs_flash.h"
#include <stdio.h>

#include "esp_wifi.h"
#include "protocol_examples_common.h"
#include <mqtt.h>
#define TAG "simple_connect_example"

void app_main(void) {
  // System initialization
  ESP_ERROR_CHECK(nvs_flash_init());
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  ESP_ERROR_CHECK(example_connect());
  mqtt_init();
  vTaskDelay(pdMS_TO_TICKS(100)); // let other tasks breathe
  i2c_scan();
  lcd_init();
  lcd_set_cursor(0, 0);
  lcd_print("Pendeln test");
}
