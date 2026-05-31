#include "mqtt.h"
#include "esp_crt_bundle.h"
#include "esp_log.h"
#include "mqtt_client.h"
#include <config.h>
static const char *MQTT_TAG = "MQTT";

static esp_mqtt_client_handle_t mqtt_client;

void mqtt_event_handler(void *handler_args, esp_event_base_t base,
                        int32_t event_id, void *event_data) {
  esp_mqtt_event_handle_t event = event_data;

  switch ((esp_mqtt_event_id_t)event_id) {
  case MQTT_EVENT_CONNECTED:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_CONNECTED");
    // Test subcription
    esp_mqtt_client_subscribe(mqtt_client, "date", 0);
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
    printf("Topic: %.*s\n", event->topic_len, event->topic);
    printf("Data: %.*s\n", event->data_len, event->data);
    break;

  case MQTT_EVENT_ERROR:
    ESP_LOGI(MQTT_TAG, "MQTT_EVENT_ERROR");
    break;

  default:
    break;
  }
}

void mqtt_init() {
  ESP_LOGI(MQTT_TAG, "TEST");

  // Following config required for MQTT over TLS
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
