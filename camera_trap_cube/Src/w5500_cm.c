#include "w5500_cm.h"
#include "tim2.h"
#include "spi4.h"
#include "W5500_Inc\socket.h"
#include "W5500_Inc\w5500.h"
#include "W5500_Inc\wizchip_conf.h"


void reset_W5500(void){
// 1. Настраиваем ножку PI8 как общий выход.
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOIEN;

	GPIOI->MODER |= GPIO_MODER_MODE8_0;
	GPIOI->MODER &= ~(GPIO_MODER_MODE8_1);

	GPIOI->PUPDR &= ~(GPIO_PUPDR_PUPD8_0);
	GPIOI->PUPDR &= ~(GPIO_PUPDR_PUPD8_1);

	GPIOI->ODR |= GPIO_ODR_OD8;		// Лог. "1"

// 2. Для сброса w5500 нужно подать на PI8 логический "0".
	GPIOI->ODR &= ~GPIO_ODR_OD8;	// Лог. "0"

// 3. Запускаем таймер TIM2 на 20мс (у ДВ 10мс, но не думаю, что это критично) ???
	initTIM2();
	resetTIM2();
	while (!(TIM2->SR & TIM_SR_UIF));

// 4. Поднимаем ножку PI8 и ждем, пока w5500 оклемается.
	GPIOI->ODR |= GPIO_ODR_OD8;		// Лог. "1"
	initTIM2();
	resetTIM2();
	while (!(TIM2->SR & TIM_SR_UIF));
}

void W5500_Select(void) {
	GPIOE->ODR &= ~GPIO_ODR_OD4;
}

void W5500_Unselect(void) {
	GPIOE->ODR |= GPIO_ODR_OD4;
	while (SPI4->SR & SPI_SR_BSY);
}

uint8_t W5500_ReadByte(void) {
	return transmit_byte_SPI(0x00);
}

void W5500_WriteByte(uint8_t byte) {
	transmit_byte_SPI(byte);
}

void init_W5500(void) {
	reset_W5500();


//==================================Проверка для РПЗ================================
//	transmitSPI();

//==================================================================================


	reg_wizchip_cs_cbfunc(W5500_Select, W5500_Unselect);
	reg_wizchip_spi_cbfunc(W5500_ReadByte, W5500_WriteByte);

	uint8_t rx_tx_buff_sizes[] = {8, 8, 0, 0, 0, 0, 0, 0};
	//wizchip_init(rx_tx_buff_sizes, rx_tx_buff_sizes);
	if (wizchip_init(rx_tx_buff_sizes, rx_tx_buff_sizes) != 0) {
		__asm__("nop");
	}

	wiz_NetInfo net_info = {
	        .mac = {0x00, 0x08, 0xdc, 0x00, 0x00, 0x01}, 	// MAC-адрес stm'ки.
	        .ip = {192, 168, 0, 2},                     	// IP-адрес
	        .sn = {255, 255, 255, 0},                   	// Маска подсети
	        .gw = {192, 168, 0, 1}                      	// Шлюз
	};

	wizchip_setnetinfo(&net_info);

}









































