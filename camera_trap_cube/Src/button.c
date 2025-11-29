#include "button.h"


void set_green_led(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

// PG7 должна быть настроена как выход в высоком состоянии, а PC8 - как выход
// с открытым стоком в состоянии логического "0".

// Обе ножки настроила на выход.
	GPIOC->MODER	|= 	GPIO_MODER_MODER8_0;
	GPIOG->MODER	|= 	GPIO_MODER_MODER7_0;

// Настроила PC8 как выход open-drain.
	GPIOC->OTYPER	|= 	GPIO_OTYPER_OT8;
	GPIOG->OTYPER	&= 	~(GPIO_OTYPER_OT7);

	GPIOG->ODR	|= 	GPIO_ODR_OD7;
	GPIOC->ODR	&= ~(GPIO_ODR_OD8);

}


void set_red_led(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOGEN;

// PG7 должна быть настроена как выход в высоком состоянии, а PC8 - как выход
// с открытым стоком в состоянии логического "0".

// Обе ножки настроила на выход.
	GPIOC->MODER	|= 	GPIO_MODER_MODER8_0;
	GPIOG->MODER	|= 	GPIO_MODER_MODER7_0;

// Настроила PG7 как выход open-drain.
	GPIOG->OTYPER	|= 	GPIO_OTYPER_OT7;
	GPIOC->OTYPER	&= 	~(GPIO_OTYPER_OT8);

	GPIOG->ODR	&= 	~(GPIO_ODR_OD7);
	GPIOC->ODR	|= GPIO_ODR_OD8;

}









