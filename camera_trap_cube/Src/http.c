#include "http.h"

#include "W5500_Inc\socket.h"
#include "W5500_Inc\w5500.h"
#include "W5500_Inc\wizchip_conf.h"
#include "w5500_cm.h"

void init_http_socket(void){

// 1. Если сокет не открыт, открыть его.
	uint8_t status = getSn_SR(HTTP_SOCKET);

	if (status == SOCK_CLOSED){
		if (socket(HTTP_SOCKET, Sn_MR_TCP, 80, 0) != HTTP_SOCKET){
			// Открываем TCP-сокет на порте 80.
			for(;;);
		}
	}

// 2. разрешить прерывания по приему данных.
	setSn_IMR(HTTP_SOCKET, Sn_IR_RECV);  // Разрешить прерывание RECV ???

// 3. Переводим сокет в режим ожидания (для сервера!)
	listen(HTTP_SOCKET);
	while (getSn_SR(HTTP_SOCKET) != SOCK_LISTEN);

}
