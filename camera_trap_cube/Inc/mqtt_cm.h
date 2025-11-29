
#ifndef MQTT_CM_H_
#define MQTT_CM_H_

#include "stm32f4xx.h"

void MQTT_Connect(void);
int MQTT_Connack(void);
void MQTT_Publish(volatile uint8_t* sdram_ptr, uint32_t image_size);

#define MQTT_PORT 1883
#define MQTT_KEEPALIVE 60
#define MQTT_CLIENT_ID "camera_trap"
#define MQTT_TOPIC "frame_topic"

#endif /* MQTT_CM_H_ */
