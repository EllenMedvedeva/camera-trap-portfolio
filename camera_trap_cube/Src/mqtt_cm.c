#include "mqtt_cm.h"
#include "w5500_cm.h"


#include "W5500_Inc\socket.h"
#include "W5500_Inc\w5500.h"
#include "W5500_Inc\wizchip_conf.h"

// Минимально необходимо реализовать типы пакетов: CONNECT, CONNACK и PUBLISH.


// CONNECT

void MQTT_Connect(void){
    uint8_t packet[128];
    uint8_t client_id[] = MQTT_CLIENT_ID;
    uint16_t client_id_len = sizeof(client_id) - 1;

    uint8_t i = 0;

// Fixed header
    packet[i++] = 0x10; // CONNECT, Reserved = 0
// Remaining Length = 10 + 2 + client_id_len
    uint8_t rem_len = 12 + client_id_len;
    packet[i++] = rem_len;

// Variable header
    packet[i++] = 0x00; packet[i++] = 0x04; // "MQIsdp"
    packet[i++] = 'M'; packet[i++] = 'Q'; packet[i++] = 'T'; packet[i++] = 'T';
    packet[i++] = 0x04;           // Protocol Level = 3 (MQTT 3.1)
    packet[i++] = 0x02;           // Connect Flags: CleanSession=1
    packet[i++] = 0x00; packet[i++] = MQTT_KEEPALIVE;  // Keep Alive (secs)

// Payload: Client ID
    packet[i++] = (client_id_len >> 8);
    packet[i++] = (client_id_len & 0xFF);
    for (uint16_t j = 0; j < client_id_len; ++j) {
        packet[i++] = client_id[j];
    }

    send(TCP_SOCKET, packet, i);
}



int MQTT_Connack(void){
    uint8_t buf[4];
    int len = 0;

    while (len < 4) {
        int r = recv(TCP_SOCKET, buf + len, 4 - len);
        if (r <= 0) return -1;
        len += r;
    }

    if (buf[0] != 0x20 || buf[1] != 0x02) return -2; // CONNACK expected
    if (buf[3] != 0x00) return -3; // Return Code != 0 -> connection refused

    return 0; // OK
}

void MQTT_Publish(volatile uint8_t* sdram_ptr, uint32_t image_size) {
    const uint8_t topic[] = MQTT_TOPIC;
    const uint16_t topic_len = sizeof(topic) - 1;

    // ==== Формируем MQTT Fixed + Variable Header ====
    uint8_t header[10 + 128]; // С запасом
    uint32_t i = 0;

    header[i++] = 0x30; // PUBLISH, QoS=0, DUP=0, RETAIN=0

    // === Remaining Length ===
    // 2 байта (длина топика) + длина топика + payload
    uint32_t rem_len = 2 + topic_len + image_size;
    uint32_t len = rem_len;
    do {
        uint8_t byte = len % 128;
        len /= 128;
        if (len > 0) byte |= 0x80;
        header[i++] = byte;
    } while (len > 0);

    // === Topic Name (2 байта длина + UTF-8) ===
    header[i++] = (topic_len >> 8);
    header[i++] = (topic_len & 0xFF);
    for (uint16_t j = 0; j < topic_len; ++j) {
        header[i++] = topic[j];
    }

    // ==== Отправка заголовка ====
    uint32_t header_len = i;
    uint32_t sent = 0;
    while (sent < header_len) {
        int result = send(TCP_SOCKET, header + sent, header_len - sent);
        if (result <= 0) {
            for (;;); // Ошибка отправки заголовка
        }
        sent += result;
    }

    // ==== Отправка Payload из SDRAM по частям ====
    const uint32_t chunk = 500; // Под MTU, можно изменить
    sent = 0;
    while (sent < image_size) {
        uint32_t to_send = image_size - sent;
        if (to_send > chunk) to_send = chunk;

        int result = send(TCP_SOCKET, (uint8_t*)(sdram_ptr + sent), to_send);
        if (result < 0) {
            for (;;); // Ошибка отправки данных
        }
        sent += result;
    }
}












































