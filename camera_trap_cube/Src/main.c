#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include "main.h"

#include "tim2.h"
#include "tim3.h"
#include "i2c.h"
#include "cam.h"
#include "dcmi.h"
#include "fmc.h"
#include "spi4.h"
#include "w5500_cm.h"
#include "dma2.h"

#include "W5500_Inc\socket.h"
#include "W5500_Inc\w5500.h"
#include "W5500_Inc\wizchip_conf.h"

#include "mqtt_cm.h"



uint8_t server_ip[4] = {192, 168, 0, 1};
uint16_t server_port = 1883;
//uint16_t server_port = 5000;
char message[] = "Hello, Ellen!";



//#define	FRAME_WIDTH		1600
//#define	FRAME_HEIGHT	1200

//#define SDRAM_FRAME_1_ADDR	((uint32_t)0xD0000000)	// 0xD0000000– 0xD03FFFFF
//#define SDRAM_FRAME_2_ADDR	((uint32_t)0xD0400000)	// 0xD0400000– 0xD07FFFFF

#define IMAGE_WORDS	(FRAME_WIDTH * FRAME_HEIGHT * 2 / 4)

volatile uint32_t *sdram_ptr_1 = (volatile uint32_t *)SDRAM_FRAME_1_ADDR;
volatile uint32_t *sdram_ptr_2 = (volatile uint32_t *)SDRAM_FRAME_2_ADDR;

volatile uint32_t words_count_1 = 0;
volatile uint32_t words_count_2 = 0;// Замена count.
volatile uint8_t frame_count = 0;

volatile uint8_t images_accepted_flag = 0;

#define IMAGE_SIZE (FRAME_WIDTH * FRAME_HEIGHT * 2)	// В байтах.

#define CHUNK_IMAGE 500	// В байтах.

uint32_t frame_base       = SDRAM_FRAME_1_ADDR;
uint16_t cur_line         = 0;
uint32_t next_line_addr   = SDRAM_FRAME_1_ADDR;
volatile bool frame_ready = false;

#define W_FULL      1600u
#define H_FULL      1200u
#define STEP        4u                  /* шаг декимации */
#define W_SMALL     (W_FULL / STEP)     /* 400 */
#define H_SMALL     (H_FULL / STEP)     /* 300 */
#define PIX_TH      25u                 /* порог пикселя */
#define FRM_TH      20000u               /* порог кадра  (~3%) */

uint32_t pair_count = 0;
 int page_flag = 0;

#if !defined(__SOFT_FP__) && defined(__ARM_FP)
  #warning "FPU is not initialized, but the project is compiling for an FPU. Please initialize the FPU before use."
#endif



	uint32_t pixel_index = 0;

int main(void)
{
// 1. Настройка системных часов.
	initClk();

// 2. Для тактирования и сброса камеры.
// Ножка PA8 настраивается как с альтернативной функцией.
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	GPIOA->MODER |= GPIO_MODER_MODER8_1;
	GPIOA->OSPEEDR |= GPIO_OSPEEDER_OSPEEDR8_1;

// Ножка PB5 является входом по умолчанию.
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

// 3. Ожидание самонастройки камеры.
	initTIM2();
	resetTIM2();
	while (!(TIM2->SR & TIM_SR_UIF));

// 4. Прежде всего инициализация I2C.
	initI2C();

// 5. Делаем программный сброс камеры (потому что аппаратный не работает по неизвестным причинам),
// во избежание ошибок при настросйке камеры.
	soft_resetCAM();

// 6. Непосредственно настройка камеры.
	settingsCAM();

// 7. Инициализация DMA для DCMI.
	initDMA2_DCMI();

// 8. Инициализация DCMI.
	initDCMI();

// 9. Инициализация FMC.
	initFMC();

// 10. Инициализация SPI.
	initSPI();

// 11. Инициализация W5500.
	init_W5500();

/*
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOHEN;
	GPIOH->MODER |= GPIO_MODER_MODE4_0;
	GPIOH->MODER &= ~(GPIO_MODER_MODE4_1);

	GPIOH->PUPDR &= ~(GPIO_PUPDR_PUPD4_0);
	GPIOH->PUPDR &= ~(GPIO_PUPDR_PUPD4_1);

	GPIOH->PUPDR |= (GPIO_OSPEEDR_OSPEED4_0);
	GPIOH->PUPDR |= (GPIO_OSPEEDR_OSPEED4_1);

	GPIOH->ODR &= ~GPIO_ODR_OD4;		// Лог. "0"
*/

//============================Эксперименты с HTTP============================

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

// 4. Ждем, пока браузер попытается что-то сказать Фотоловушке.
//	while (1){
/*
		uint8_t status = getSn_SR(HTTP_SOCKET);

		if (status == SOCK_ESTABLISHED){	// Браузер подключился!

// Надо дождаться приема данных от браузера - либо в цикле читать состояние
// флага Sn_IR.RECV, либо следить за ножкой IQR.
// Можно еще следить за объемом данных в буфере приема, но это не особо правильно,
// потому что я пока точно не знаю, чколько данных должно прийти.

// Пока что будем читать состояние флага в цикле для простоты.

// Sn_IR.RECV выставляется, если в буфер принят хотя бы один байт и передача
// TCP-пакета завершена.

			uint16_t data_size;
			uint8_t ir;

			// Проверяем флаг прерывания RECV
			ir = getSn_IR(HTTP_SOCKET);
			if (ir & Sn_IR_RECV) {
			    // 1. Сбрасываем флаг прерывания сразу
			    setSn_IR(HTTP_SOCKET, Sn_IR_RECV);

			    // 2. Получаем размер данных (может быть 0 после сброса флага)
			    data_size = getSn_RX_RSR(HTTP_SOCKET);

			    if (data_size >= 5) {  // Минимум для определения GET/POST
			        // 3. Читаем только первые 5 байт для определения типа запроса
			        uint8_t tmp[5];
			        recv(HTTP_SOCKET, tmp, 5);

			        // 4. Формируем ответ в зависимости от типа запроса
			        const char* response;
			        if (tmp[0] == 'G') {  // GET
			        	if(page_flag == 0){
			        		send_page_1();
			        	}
			        }

			        else if (tmp[0] == 'P') {  // POST
			        	uint8_t c;
			        	uint16_t content_length = 0;
			        	uint8_t headers_ended = 0;

			        	    // 1. Читаем заголовки до пустой строки
			        	    while(!headers_ended) {
			        	        char line[128];
			        	        uint8_t pos = 0;

			        	        // Читаем строку до \r\n
			        	        while(pos < sizeof(line)-1) {
			        	            if(recv(HTTP_SOCKET, &c, 1) <= 0) break; // Ошибка чтения
			        	            if(c == '\n' && pos > 0 && line[pos-1] == '\r') break;
			        	            line[pos++] = c;
			        	        }

			        	        // Проверяем пустую строку (конец заголовков)
			        	        if(pos == 1 && line[0] == '\r') {
			        	            headers_ended = 1;
			        	            break;
			        	        }

			        	        line[pos-1] = '\0'; // Убираем \r

			        	        // Ищем Content-Length только в заголовках
			        	        if(!headers_ended && strncmp(line, "Content-Length:", 15) == 0) {
			        	            content_length = atoi(line + 15);
			        	        }
			        	    }

			        	    // 2. Читаем только тело запроса

			        	        uint8_t post_data[256]= {0};
			        	        recv(HTTP_SOCKET, post_data, 40);


			        	        // 4. Формирование ответа
			        	        const char* response_template =
			        	            "HTTP/1.1 200 OK\r\n"
			        	        	"Content-Type: text/html; charset=utf-8\r\n"
			        	            "Connection: close\r\n"
			        	            "\r\n"
			        	            "<!DOCTYPE html>"
			        	            "<html><body>"
			        	            "<h1>Сообщение получено!</h1>"
			        	            "</body></html>";

			        	        char response[512];
			        	        snprintf(response, sizeof(response), response_template,
			        	                message ? message : "(пусто)");

			        	        // 5. Отправка ответа
			        	        send(HTTP_SOCKET, (uint8_t*)response, strlen(response));



			        	        for(;;);
			        	}
			        else {
			            response = "HTTP/1.1 400 Bad Request\r\n\r\n";
			        }

			        // 5. Очищаем оставшиеся данные в буфере
			        while (getSn_RX_RSR(HTTP_SOCKET) > 0) {
			            uint8_t trash;
			            recv(HTTP_SOCKET, &trash, 1);
			        }

			        // 6. Закрываем соединение
			        disconnect(HTTP_SOCKET);
			        close(HTTP_SOCKET);

			        // 7. Переоткрываем сокет
			        socket(HTTP_SOCKET, Sn_MR_TCP, 80, 0);
			        listen(HTTP_SOCKET);
			    }
			}
		}
	}
*/




//===========================================================================











// 11. Запускаем режим захвата одного кадра.
	DCMI->CR |= DCMI_CR_ENABLE;
	DCMI->CR |= DCMI_CR_CAPTURE;	// Именно в такой последовательности!


	while(1){
		uint8_t status = getSn_SR(HTTP_SOCKET);

				if (status == SOCK_ESTABLISHED){	// Браузер подключился!

		// Надо дождаться приема данных от браузера - либо в цикле читать состояние
		// флага Sn_IR.RECV, либо следить за ножкой IQR.
		// Можно еще следить за объемом данных в буфере приема, но это не особо правильно,
		// потому что я пока точно не знаю, чколько данных должно прийти.

		// Пока что будем читать состояние флага в цикле для простоты.

		// Sn_IR.RECV выставляется, если в буфер принят хотя бы один байт и передача
		// TCP-пакета завершена.

					uint16_t data_size;
					uint8_t ir;

					// Проверяем флаг прерывания RECV
					ir = getSn_IR(HTTP_SOCKET);
					if (ir & Sn_IR_RECV) {
					    // 1. Сбрасываем флаг прерывания сразу
					    setSn_IR(HTTP_SOCKET, Sn_IR_RECV);

					    // 2. Получаем размер данных (может быть 0 после сброса флага)
					    data_size = getSn_RX_RSR(HTTP_SOCKET);

					    if (data_size >= 5) {  // Минимум для определения GET/POST
					        // 3. Читаем только первые 5 байт для определения типа запроса
					        uint8_t tmp[5];
					        recv(HTTP_SOCKET, tmp, 5);

					        // 4. Формируем ответ в зависимости от типа запроса
					        const char* response;
					        if (tmp[0] == 'G') {  // GET
					        	if(page_flag == 0){
					        		send_page_1();
					        	}
					        }

					        else if (tmp[0] == 'P') {  // POST
					        	uint8_t c;
					        	uint16_t content_length = 0;
					        	uint8_t headers_ended = 0;

					        	    // 1. Читаем заголовки до пустой строки
					        	    while(!headers_ended) {
					        	        char line[128];
					        	        uint8_t pos = 0;

					        	        // Читаем строку до \r\n
					        	        while(pos < sizeof(line)-1) {
					        	            if(recv(HTTP_SOCKET, &c, 1) <= 0) break; // Ошибка чтения
					        	            if(c == '\n' && pos > 0 && line[pos-1] == '\r') break;
					        	            line[pos++] = c;
					        	        }

					        	        // Проверяем пустую строку (конец заголовков)
					        	        if(pos == 1 && line[0] == '\r') {
					        	            headers_ended = 1;
					        	            break;
					        	        }

					        	        line[pos-1] = '\0'; // Убираем \r

					        	        // Ищем Content-Length только в заголовках
					        	        if(!headers_ended && strncmp(line, "Content-Length:", 15) == 0) {
					        	            content_length = atoi(line + 15);
					        	        }
					        	    }

					        	    // 2. Читаем только тело запроса

					        	        uint8_t post_data[256]= {0};
					        	        recv(HTTP_SOCKET, post_data, 40);


					        	        // 4. Формирование ответа
					        	        const char* response_template =
					        	            "HTTP/1.1 200 OK\r\n"
					        	        	"Content-Type: text/html; charset=utf-8\r\n"
					        	            "Connection: close\r\n"
					        	            "\r\n"
					        	            "<!DOCTYPE html>"
					        	            "<html><body>"
					        	            "<h1>Сообщение получено!</h1>"
					        	            "</body></html>";

					        	        char response[512];
					        	        snprintf(response, sizeof(response), response_template,
					        	                message ? message : "(пусто)");

					        	        // 5. Отправка ответа
					        	        send(HTTP_SOCKET, (uint8_t*)response, strlen(response));



					        	        for(;;);
					        	}
					        else {
					            response = "HTTP/1.1 400 Bad Request\r\n\r\n";
					        }

					        // 5. Очищаем оставшиеся данные в буфере
					        while (getSn_RX_RSR(HTTP_SOCKET) > 0) {
					            uint8_t trash;
					            recv(HTTP_SOCKET, &trash, 1);
					        }

					        // 6. Закрываем соединение
					        disconnect(HTTP_SOCKET);
					        close(HTTP_SOCKET);

					        // 7. Переоткрываем сокет
					        socket(HTTP_SOCKET, Sn_MR_TCP, 80, 0);
					        listen(HTTP_SOCKET);
					    }
					}
				}




		if(images_accepted_flag == 1){
		// Если оба изображения приняты, мы начинаем их преобразование.

			convert_frames_to_gray();

			if (detect_motion()) {
				//send_frame_2_W5500();       /* передаём без reconnect */
				send_frame_mqtt();
			}

			images_accepted_flag = 0;
			pair_count++;

// Подготовиться к захвату новой пары изображений.
			frame_count = 0;
// Подготовка DMA к получению первого изображения.
			frame_base 		= SDRAM_FRAME_1_ADDR;
			cur_line		= 0;
			next_line_addr	= SDRAM_FRAME_1_ADDR;

			DMA2_Stream1->M0AR = next_line_addr;
			DMA2_Stream1->NDTR = WORDS_PER_LINE;
			DMA2_Stream1->CR  |= DMA_SxCR_EN;

// Запустить DCMI ещё на один кадр.
			DCMI->CR |= DCMI_CR_CAPTURE;

		}else{
		// Новая пара изображений еще не получена.





		}
	}

}


void initClk(void){
// 1. Включаем внешний источник тактирования.
	RCC->CR |= RCC_CR_HSEON;
// 2. Ждем, пока HSE включится.
	while(!(RCC->CR & RCC_CR_HSERDY)){};

// 3. Настраиваем PLL (настройка осуществляется при отключенном PLL).
	RCC->PLLCFGR &= ~(RCC_PLLCFGR_PLLM | RCC_PLLCFGR_PLLN | RCC_PLLCFGR_PLLP | RCC_PLLCFGR_PLLSRC);
	RCC->PLLCFGR |=	(8 << RCC_PLLCFGR_PLLM_Pos)
	             | 	(336 << RCC_PLLCFGR_PLLN_Pos)
	             | 	(0 << RCC_PLLCFGR_PLLP_Pos)
	             | 	RCC_PLLCFGR_PLLSRC_HSE;

// 5. Настраиваем флэш-память (стр. 81 и 99 RM)!!!
	FLASH->ACR &= ~FLASH_ACR_LATENCY;
	FLASH->ACR |= FLASH_ACR_LATENCY_5WS;
	while ((FLASH->ACR & FLASH_ACR_LATENCY) != FLASH_ACR_LATENCY_5WS);

// 6. Включаем PLL.
	RCC->CR |= RCC_CR_PLLON;
	while(!(RCC->CR & RCC_CR_PLLRDY)){};

// 7. Последние настройки и переключение тактирования с внутренних часов на PLL.
	RCC->CFGR |= RCC_CFGR_SW_1;
	RCC->CFGR &= ~RCC_CFGR_PPRE1;
	RCC->CFGR |= RCC_CFGR_PPRE1_DIV4;
	RCC->CFGR |= RCC_CFGR_PPRE2_DIV2;
	RCC->CFGR |= RCC_CFGR_MCO1_1;
	while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);


// I2C и UART1 висит на шине APB1, DCMI висит на шине AHB2, FMC - на AHB3, DMA - на AHB.
// DCMI, FMC и DMA должны тактироваться с максимальной частотой.
}



void DCMI_IRQHandler(void){

	if (DCMI->MISR & DCMI_MISR_FRAME_MIS){

        DCMI->ICR = DCMI_ICR_FRAME_ISC;

        ++frame_count;

        if (frame_count == 1){

// Подготовка DMA к получению второго изображения.
            frame_base       = SDRAM_FRAME_2_ADDR;
            cur_line         = 0;
            next_line_addr   = SDRAM_FRAME_2_ADDR;

            DMA2_Stream1->M0AR = next_line_addr;
            DMA2_Stream1->NDTR = WORDS_PER_LINE;
            DMA2_Stream1->CR  |= DMA_SxCR_EN;


// Запустить DCMI ещё на один кадр.
            DCMI->CR |= DCMI_CR_CAPTURE;

        }else if (frame_count == 2){

            images_accepted_flag = 1;

        }
    }
}



void send_frame_2_W5500(void) {

	if (socket(TCP_SOCKET, Sn_MR_TCP, 5000, 0) == TCP_SOCKET) {
	    if (getSn_SR(TCP_SOCKET) == SOCK_INIT) {

	        connect(TCP_SOCKET, server_ip, server_port);
	        while (getSn_SR(TCP_SOCKET) != SOCK_ESTABLISHED);

	        uint32_t total_bytes = 0;
	        uint32_t total_words = IMAGE_SIZE / 2;

	        volatile uint16_t* sdram_ptr = (volatile uint16_t*)SDRAM_FRAME_2_ADDR; // Не убирай эту строчку.

	        for (uint32_t i = 0; i < total_words; i += (CHUNK_IMAGE / 2)) {

	            uint16_t tx_buffer[CHUNK_IMAGE / 2];

	            // Копируем данные из SDRAM
	            for (uint32_t j = 0; j < (CHUNK_IMAGE / 2) && (i + j) < total_words; ++j) {
	                tx_buffer[j] = *(sdram_ptr + i + j);
	            }

	            uint16_t bytes_to_send = CHUNK_IMAGE;
	            if ((i + (CHUNK_IMAGE / 2)) > total_words) {
	                bytes_to_send = (total_words - i) * 2;  // последний неполный блок
	            }

	            uint8_t* byte_ptr = (uint8_t*)tx_buffer;
	            uint16_t sent = 0;

	            while (sent < bytes_to_send) {
	                int result = send(TCP_SOCKET, byte_ptr + sent, bytes_to_send - sent);
	                if (result <= 0) {
	                    for (;;); // ошибка передачи
	                }
	                sent += result;
	            }

	            total_bytes += sent;
	        }
	    }
//	    close(TCP_SOCKET);
	    while ((getSn_IR(TCP_SOCKET) & Sn_IR_SENDOK) == 0);

	    setSn_IR(TCP_SOCKET, Sn_IR_SENDOK);

	    disconnect(TCP_SOCKET);

	}
}



static inline uint8_t rgb565_to_y(uint16_t p){
    uint8_t r = (p >> 8) & 0xF8;   // R5 → 8 бит
    uint8_t g = (p >> 3) & 0xFC;   // G6 → 8 бит
    uint8_t b = (p << 3) & 0xF8;   // B5 → 8 бит
    return (r >> 2) + (g >> 1) + (b >> 3);
}

void convert_frames_to_gray(void){
    uint32_t i;

// Для изображения 1:
    for (i = 0; i < PIXELS; ++i)
        FRAME1_Y[i] = rgb565_to_y(FRAME1_RGB[i]);

// Для изображения 2:
    for (i = 0; i < PIXELS; ++i)
        FRAME2_Y[i] = rgb565_to_y(FRAME2_RGB[i]);
}



void send_frame_Y1_W5500(void){

	if (socket(TCP_SOCKET, Sn_MR_TCP, 5000, 0) == TCP_SOCKET) {
	    if (getSn_SR(TCP_SOCKET) == SOCK_INIT) {

	        connect(TCP_SOCKET, server_ip, server_port);
	        while (getSn_SR(TCP_SOCKET) != SOCK_ESTABLISHED);

	        uint32_t total_bytes  = 0;
	        uint32_t total_chunks = IMAGE_SIZE_GRAY / CHUNK_GRAY;

	        volatile uint8_t* sdram_ptr = (volatile uint8_t*)SDRAM_FRAME_Y1_ADDR; // Не убирай эту строчку.

	        for (uint32_t i = 0; i < total_chunks; ++i) {

	            uint8_t tx_buffer[CHUNK_GRAY];

	            /* Копируем данные из SDRAM */
	            for (uint32_t j = 0; j < CHUNK_GRAY; ++j) {
	                tx_buffer[j] = *(sdram_ptr + i * CHUNK_GRAY + j);
	            }

	            uint16_t bytes_to_send = CHUNK_GRAY;

	            /* последний неполный блок */
	            if ((i + 1 == total_chunks) && (IMAGE_SIZE_GRAY % CHUNK_GRAY)) {
	                bytes_to_send = IMAGE_SIZE_GRAY % CHUNK_GRAY;
	            }

	            uint16_t sent = 0;
	            while (sent < bytes_to_send) {
	                int result = send(TCP_SOCKET, tx_buffer + sent, bytes_to_send - sent);
	                if (result <= 0) {
	                    for (;;); // ошибка передачи
	                }
	                sent += result;
	            }

	            total_bytes += sent;
	        }
	    }
//	    close(TCP_SOCKET);

	    while (getSn_TX_FSR(TCP_SOCKET) != getSn_TXBUF_SIZE(TCP_SOCKET));

	    disconnect(TCP_SOCKET);

	    while (getSn_SR(TCP_SOCKET) != SOCK_CLOSED);

	    close(TCP_SOCKET);

	}
}

bool detect_motion(void)
{
    uint32_t changes = 0;	// Счетчик изменившихся точек.

    for (uint32_t y = 0; y < H_FULL; y += STEP){	// Цикл по строкам.

        const uint8_t *row0 = FRAME1_Y + y * W_FULL;	// Указатели на начало рассматриваемой строки.
        const uint8_t *row1 = FRAME2_Y + y * W_FULL;

        for (uint32_t x = 0; x < W_FULL; x += STEP){	// Цикл по столбцам.
            uint8_t diff = (row0[x] > row1[x])			// Вычисляем абсолютную разницу яркостей.
                           ? row0[x] - row1[x]
                           : row1[x] - row0[x];

            if (diff >= PIX_TH){
                if (++changes >= FRM_TH)
                    return true;	// Движение найдено, ранний выход.
            }
        }
    }
    return false;	// Изменений мало.
}

void send_frame_mqtt(void){
    uint8_t status = getSn_SR(TCP_SOCKET);

    if (status != SOCK_ESTABLISHED) {

    	// Если сокет ещё не открыт, создаём его:
        if (status == SOCK_CLOSED) {
            if (socket(TCP_SOCKET, Sn_MR_TCP, 5000, 0) != TCP_SOCKET){
                return;
            }
        }

        // Инициализация соединения
        if (getSn_SR(TCP_SOCKET) == SOCK_INIT){
            connect(TCP_SOCKET, server_ip, server_port);

            // Ожидание установления соединения
            while (getSn_SR(TCP_SOCKET) != SOCK_ESTABLISHED);
        }
    }

// Отправка CONNECT пакета. Один раз, а потом сколь угодно много PUBLISH.
    MQTT_Connect();

// На наш CONNECT брокер должен ответить CONNACK.

// Проверка CONNACK.
    if (MQTT_Connack() == 0) {
    // Отправка изображения напрямую из SDRAM
        MQTT_Publish((volatile uint8_t*)SDRAM_FRAME_2_ADDR, IMAGE_SIZE);
    }

// Завершение соединения
    while ((getSn_IR(TCP_SOCKET) & Sn_IR_SENDOK) == 0);
    setSn_IR(TCP_SOCKET, Sn_IR_SENDOK);
    disconnect(TCP_SOCKET);
}



void send_page_1(void){

	const char web_page[] =
	"HTTP/1.1 200 OK\r\n"
	"Content-Type: text/html; charset=utf-8\r\n"
	"Connection: close\r\n"
	"\r\n"
	"<!DOCTYPE html>"
	"<html>"
	"<head>"
	"<title>Фотоловушка</title>"
	"<meta charset='UTF-8'>"
	"<style>"
	"  html, body {"
	"    height: 100%;"
	"    margin: 0;"
	"    padding: 0;"
	"    overflow: hidden;"  // Отключаем прокрутку
	"  }"
	"  body {"
	"    background-color: #FFD6E7;"
	"    font-family: Arial, sans-serif;"
	"    text-align: center;"
	"    display: flex;"
	"    flex-direction: column;"
	"    min-height: 100vh;"  // Минимальная высота - весь экран
	"  }"
	"  h1 {"
	"    color: #C2185B;"
	"    font-size: 2.5em;"
	"    margin-bottom: 30px;"
	"    text-transform: uppercase;"
	"  }"
	"  .form-container {"
	"    background-color: white;"
	"    border-radius: 10px;"
	"    padding: 20px;"
	"    max-width: 500px;"
	"    margin: 20px auto;"  // Добавим отступ сверху и снизу
	"    box-shadow: 0 2px 10px rgba(0,0,0,0.1);"
	"  }"
	"  input[type='text'] {"
	"    width: 90%;"
	"    padding: 8px;"  // Уменьшили padding для компактности
	"    margin-bottom: 15px;"
	"    border: 1px solid #FF80AB;"
	"    border-radius: 5px;"
	"    box-sizing: border-box;"
	"    height: 36px;"  // Фиксированная высота
	"  }"
	"  button {"
	"    background-color: #FF80AB;"
	"    color: white;"
	"    border: none;"
	"    padding: 10px 20px;"
	"    border-radius: 5px;"
	"    cursor: pointer;"
	"    font-size: 1em;"
	"  }"
	"  button:hover {"
	"    background-color: #F50057;"
	"  }"
	"  footer {"
	"    margin-top: auto;"  // Прижимаем футер к низу
	"    padding: 15px;"
	"    background-color: #AD1457;"
	"    color: white;"
	"    font-size: 0.8em;"
	"    width: 100%;"
	"  }"
	"</style>"
	"</head>"
	"<body>"
	"  <h1>ФОТОЛОВУШКА</h1>"
	"  <div class=\"form-container\">"
	"    <form action=\"/submit\" method=\"post\">"
	"      <input type=\"text\" name=\"message\" placeholder=\"Введите текст...\">"
	"      <br>"
	"      <button type=\"submit\">Отправить</button>"
	"    </form>"
	"  </div>"
	"  <footer>"
	"    <p>© 2025 Фотоловушка v1.0</p>"
	"  </footer>"
	"</body>"
	"</html>";

send(HTTP_SOCKET, (uint8_t*)web_page, sizeof(web_page)-1);
//while(!(getSn_IR(HTTP_SOCKET) & Sn_IR_SENDOK));
page_flag = 1;
}
