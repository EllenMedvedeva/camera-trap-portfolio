#include "tim3.h"

// TIM3 настраивается на 200мrс и вызывается, когда нужно сбросить камеру
// программно, но обязательно после ее самостоятельного сброса.

void initTIM3(void){

	RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
// TIM3 подключен к APB1 (45 MHz), т.е. 168Мгц надо поделить минимум на 4.
// Мы это уже сделали и получили APB1 = 42 MHz.
// На стр. 154 RM сказано, что если HCLK делится более, чем на 1, то
// частота таймеров на шине APB1 удваивается. Поулчаем, что APB1 = 84 MHz.

	TIM3->CR1 |= TIM_CR1_URS;

// f[TIM3] = f[APB1]/(PSC + 1) => PSC = (f[APB1]/f[TIM3]) - 1.
// Пусть T[TIM3] = 100мкс, тогда f[TIM3] = 10 кГц. PSC = 8 400 - 1.
// PSC занимает 16 бит, поэтому рассчитанное значенеи допустимо.
// Тогда для 200мкс нужно два тика таймера.

	TIM3->PSC = 8400 - 1;
	TIM3->ARR = 2-1;

}

void resetTIM3(void){

	TIM3->CR1 |= TIM_CR1_OPM;	// Счетчик не останавливается после обновления (для редактирования регистра ???)
	TIM3->EGR |= TIM_EGR_UG;	// Обновить аппаратно все регистры таймера.
	TIM3->SR &= ~TIM_SR_UIF;	// Сбросить флаг прерывания.

	TIM3->CR1 |= TIM_CR1_CEN;	// Включаем таймер.

}

void testTIM3(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	GPIOB->MODER |= GPIO_MODER_MODE5_0;
	GPIOB->MODER &= ~(GPIO_MODER_MODE5_1);

	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_0);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_1);

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1"

	initTIM3();
	resetTIM3();
	GPIOB->ODR &= ~GPIO_ODR_OD5;	// Лог. "0"
	while (!(TIM3->SR & TIM_SR_UIF));

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1

}
