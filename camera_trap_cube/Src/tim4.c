#include "tim4.h"

// TIM4 настраивается на 100мrс и вызывается при инициализации FMC.

void initTIM4(void){

	RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;
// TIM4 подключен к APB1 (45 MHz), т.е. 168Мгц надо поделить минимум на 4.
// Мы это уже сделали и получили APB1 = 42 MHz.
// На стр. 154 RM сказано, что если HCLK делится более, чем на 1, то
// частота таймеров на шине APB1 удваивается. Поулчаем, что APB1 = 84 MHz.

	TIM4->CR1 |= TIM_CR1_URS;

// f[TIM4] = f[APB1]/(PSC + 1) => PSC = (f[APB1]/f[TIM4]) - 1.
// Пусть T[TIM4] = 50мкс, тогда f[TIM4] = 20 кГц. PSC = 4 200 - 1.
// PSC занимает 16 бит, поэтому рассчитанное значенеи допустимо.
// Тогда для 100мкс нужно два тика таймера.

	TIM4->PSC = 4200 - 1;
	TIM4->ARR = 3-1;

}

void resetTIM4(void){

	TIM4->CR1 |= TIM_CR1_OPM;	// Счетчик не останавливается после обновления (для редактирования регистра ???)
	TIM4->EGR |= TIM_EGR_UG;	// Обновить аппаратно все регистры таймера.
	TIM4->SR &= ~TIM_SR_UIF;	// Сбросить флаг прерывания.

	TIM4->CR1 |= TIM_CR1_CEN;	// Включаем таймер.

}

void testTIM4(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	GPIOB->MODER |= GPIO_MODER_MODE5_0;
	GPIOB->MODER &= ~(GPIO_MODER_MODE5_1);

	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_0);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_1);

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1"

	initTIM4();
	resetTIM4();
	GPIOB->ODR &= ~GPIO_ODR_OD5;	// Лог. "0"
	while (!(TIM4->SR & TIM_SR_UIF));

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1

}
