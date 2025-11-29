#include "tim2.h"

// TIM2 настраивается на 20мс и вызывается один раз при подаче питания на плату,
// чтобы не мешать камере делать жесткий сброс.

void initTIM2(void){

	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
// TIM2 подключен к APB1 (45 MHz), т.е. 168Мгц надо поделить минимум на 4.
// Мы это уже сделали и получили APB1 = 42 MHz.
// На стр. 154 RM сказано, что если HCLK делится более, чем на 1, то
// частота таймеров на шине APB1 удваивается. Поулчаем, что APB1 = 84 MHz.

	TIM2->CR1 |= TIM_CR1_URS;

// f[TIM2] = f[APB1]/(PSC + 1) => PSC = (f[APB1]/f[TIM2]) - 1.
// Пусть PSC = 42 000 - 1 (PSC занимает 16 бит, поэтому такое значение допустимо).
// Тогда f[TIM2] = 2 кГц, т.е. T[TIM2] = 0,5 мс.
// следовательно для отсчета 20 мс нужно 40 тиков таймера.

	TIM2->PSC = 42000 - 1;
	TIM2->ARR = 40;	// Тут не должно быть 0, иначе таймер просто не работает!

}

void resetTIM2(void){

	TIM2->CR1 |= TIM_CR1_OPM;	// Счетчик не останавливается после обновления (для редактирования регистра ???)
	TIM2->EGR |= TIM_EGR_UG;	// Обновить аппаратно все регистры таймера.
	TIM2->SR &= ~TIM_SR_UIF;	// Сбросить флаг прерывания.

	TIM2->CR1 |= TIM_CR1_CEN;	// Включаем таймер.

}

void testTIM2(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
	GPIOB->MODER |= GPIO_MODER_MODE5_0;
	GPIOB->MODER &= ~(GPIO_MODER_MODE5_1);

	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_0);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_1);

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1"

	initTIM2();
	resetTIM2();
	GPIOB->ODR &= ~GPIO_ODR_OD5;	// Лог. "0"
	while (!(TIM2->SR & TIM_SR_UIF));

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1

}
