#ifndef MQTT_H
#define MQTT_H

#include "esp_event_base.h"
#include <stdint.h>
void mqtt_init();

void mqtt_event_handler(void *handler_args, esp_event_base_t base,
                        int32_t event_id, void *event_data);
#endif // !MQTT_H
