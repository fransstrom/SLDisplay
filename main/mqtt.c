#include "mqtt.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"
#include "lcd.h"
#include "mqtt_client.h"
#include <config.h>
#include <stdio.h>
#include <string.h>
static const char *MQTT_TAG = "MQTT";

static esp_mqtt_client_handle_t mqtt_client;

static void handle_mqtt_data(esp_mqtt_event_handle_t event) {
  char topic[64] = {0};
  char buf[32] = {0};

  snprintf(topic, sizeof(topic), "%.*s", event->topic_len, event->topic);
  snprintf(buf, sizeof(buf), "%.*s", event->data_len, event->data);

  ESP_LOGI(MQTT_TAG, "Topic: %s | Data: %s", topic, buf);

  if (strcmp(topic, "sl/route_title") == 0) {
    lcd_clear_row(0);
    lcd_set_cursor(0, 0);
    lcd_print(buf);
  } else if (strcmp(topic, "sl/departure") == 0) {
    strcat(buf, " minutes");
    lcd_clear_row(1);
    lcd_set_cursor(0, 1);
    lcd_print(buf);
  }
}
void mqtt_event_handler(void *handler_args, esp_event_base_t base,
                        int32_t event_id, void *event_data) {
  esp_mqtt_event_handle_t event = event_data;

  switch ((esp_mqtt_event_id_t)event_id) {
  case MQTT_EVENT_CONNECTED:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_CONNECTED");
    // Subscribe to sl topics
    esp_mqtt_client_subscribe(mqtt_client, "sl/departure", 0);
    esp_mqtt_client_subscribe(mqtt_client, "sl/route_title", 0);
    ESP_LOGI(MQTT_TAG, "Subscribed to date");
    break;

  case MQTT_EVENT_DISCONNECTED:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_DISCONNECTED");
    break;

  case MQTT_EVENT_SUBSCRIBED:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", event->msg_id);
    break;

  case MQTT_EVENT_PUBLISHED:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", event->msg_id);
    break;

  case MQTT_EVENT_DATA:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_DATA");
    handle_mqtt_data(event_data);
    break;

  case MQTT_EVENT_ERROR:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_ERROR");
    break;

  default:
    break;
  }
}

void mqtt_init() {

  // Following config is required for MQTT over TLS
  const esp_mqtt_client_config_t mqtt_cfg = {
      .broker.address.hostname = CONFIG_MQTT_BROKER_URI,
      .broker.address.port = 8883,
      .credentials.username = CONFIG_MQTT_USERNAME,
      .credentials.authentication.password = CONFIG_MQTT_PASSWORD,
      .broker.address.transport = MQTT_TRANSPORT_OVER_SSL,
      .broker.verification.crt_bundle_attach = esp_crt_bundle_attach,
  };

  mqtt_client = esp_mqtt_client_init(&mqtt_cfg);

  esp_mqtt_client_register_event(mqtt_client, ESP_EVENT_ANY_ID,
                                 mqtt_event_handler, NULL);
  esp_mqtt_client_start(mqtt_client);
}
