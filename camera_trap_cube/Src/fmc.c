#include "fmc.h"
#include "tim4.h"


void initFMC(void){
// Цоколевка FMC:
// 1. 	FMC_A0 		- PF0,			11.	FMC_A9 	- PF15,		21.	FMC_D11 	- PE14,		31.	FMC_BA1 	- PG5,
// 2. 	FMC_A1 		- PF1,			12.	FMC_A10	- PG0,		22.	FMC_D12 	- PE15,		32.	FMC_SDCLK 	- PG8,
// 3. 	FMC_A2 		- PF2,			13.	FMC_A11 - PG1,		23.	FMC_SDEN1 	- PH6,		33.	FMC_D2 		- PD0,
// 4. 	FMC_A4 		- PF4,			14.	FMC_D4 	- PE7,		24.	FMC_SDCKE1	- PH7,		34.	FMC_D3 		- PD1,
// 5. 	FMC_A5 		- PF5,			15.	FMC_D5 	- PE8,		25.	FMC_D13 	- PD8,		35.	FMC_SDNCAS	- PG15,
// 6. 	FMC_SDNWE 	- PC0 (PH5),	16.	FMC_D6 	- PE9,		26.	FMC_D14 	- PD9,		36.	FMC_NBL0 	- PE0,
// 7. 	FMC_SDNRAS 	- PF11,			17.	FMC_D7 	- PE10,		27.	FMC_D15 	- PD10,		37.	FMC_NBL1 	- PE1.
// 8. 	FMC_A6 		- PF12,			18.	FMC_D8 	- PE11,		28.	FMC_D0 		- PD14,
// 9. 	FMC_A7 		- PF13,			19.	FMC_D9 	- PE12,		29.	FMC_D1 		- PD15,
// 10.	FMC_A8 		- PF14,			20.	FMC_D10 - PE13,		30.	FMC_BA0 	- PG4,

// Итак, для FMC импользуются порты C,D,E,F,G и H.

// 1. Включаем тактирование портов C,D,E,F,G,H.
	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN |
					RCC_AHB1ENR_GPIODEN |
					RCC_AHB1ENR_GPIOEEN |
					RCC_AHB1ENR_GPIOFEN |
					RCC_AHB1ENR_GPIOGEN |
					RCC_AHB1ENR_GPIOHEN	;
// Видимо в данной версии МК альтернативные функции для портов руками
// включать не надо.

// 2. Включаем тактирование модуля FMC.
	RCC->AHB3ENR |= RCC_AHB3ENR_FMCEN;

// 3. Настраиваем ножки на портах.

//---------------------------------------------------------------------------
//-----------------------------НАСТРОЙКА ПОРТА C-----------------------------
//---------------------------------------------------------------------------

// 1. Настраиваем ножку PC0 как с альтернативной функцией.
		GPIOC->MODER	|= 	GPIO_MODER_MODER0_1;

// Регистр OTYPER не настраиваем, т.е. все ножки порта по умолчанию остаются
// в режиме push-pull.

// 2. Настраиваем ножку PC0 на очень высокую скорость.
		GPIOC->OSPEEDR	|= 	GPIO_OSPEEDR_OSPEED0;

// Регистр PUPDR оставляем без изменений, т.е. ножка PC0 остается
// без подтяжек.

// 3. Указываем для ножки PC0 альтернативную функцию AF12.

		GPIOC->AFR[0]	|=	(0xC << (0 * 4));
//---------------------------------------------------------------------------
//--------------------------КОНЕЦ НАСТРОЙКИ ПОРТА C--------------------------
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//-----------------------------НАСТРОЙКА ПОРТА D-----------------------------
//---------------------------------------------------------------------------

// 1. Настраиваем ножки PD0-PD1, PD8-PD10, PD14-PD15 как с альтернативной
// функцией.
	GPIOD->MODER	|= 	GPIO_MODER_MODER0_1 	|
						GPIO_MODER_MODER1_1 	|
						GPIO_MODER_MODER8_1 	|
						GPIO_MODER_MODER9_1 	|
						GPIO_MODER_MODER10_1 	|
						GPIO_MODER_MODER14_1 	|
						GPIO_MODER_MODER15_1	;

// Регистр OTYPER не настраиваем, т.е. все ножки порта по умолчанию остаются
// в режиме push-pull.

// 2. Настраиваем ножки PD0-PD1, PD8-PD10, PD14-PD15 на очень высокую скорость.
	GPIOD->OSPEEDR	|= 	GPIO_OSPEEDR_OSPEED0 	|
						GPIO_OSPEEDR_OSPEED1 	|
						GPIO_OSPEEDR_OSPEED8 	|
						GPIO_OSPEEDR_OSPEED9 	|
						GPIO_OSPEEDR_OSPEED10 	|
						GPIO_OSPEEDR_OSPEED14 	|
						GPIO_OSPEEDR_OSPEED15	;

// Регистр PUPDR оставляем без изменений, т.е. все ножки порта D остаются
// без подтяжек.

// 3. Указываем для ножек PD0-PD1, PD8-PD10, PD14-PD15 альтернативную
// функцию AF12.

	GPIOD->AFR[0]	|=	(0xC << (0 * 4)) |    // Установка AF12 для PD0
						(0xC << (1 * 4));     // Установка AF12 для PD1

	GPIOD->AFR[1]	|= 	(12 << (0 * 4))  | // PD8
						(12 << (1 * 4))  | // PD9
						(12 << (2 * 4))  | // PD10
						(12 << (6 * 4))  | // PD14
						(12 << (7 * 4));   // PD15
//---------------------------------------------------------------------------
//--------------------------КОНЕЦ НАСТРОЙКИ ПОРТА D--------------------------
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//-----------------------------НАСТРОЙКА ПОРТА E-----------------------------
//---------------------------------------------------------------------------

// 1. Настраиваем ножки PE0-PE1, PE7-PE15 как с альтернативной функцией.
	GPIOE->MODER	|= 	GPIO_MODER_MODER0_1 	|
						GPIO_MODER_MODER1_1 	|
						GPIO_MODER_MODER7_1 	|
						GPIO_MODER_MODER8_1 	|
						GPIO_MODER_MODER9_1 	|
						GPIO_MODER_MODER10_1 	|
						GPIO_MODER_MODER11_1 	|
						GPIO_MODER_MODER12_1 	|
						GPIO_MODER_MODER13_1 	|
						GPIO_MODER_MODER14_1 	|
						GPIO_MODER_MODER15_1	;

// 2. Настраиваем ножки PE0-PE1, PE7-PE15 на очень высокую скорость.
	GPIOE->OSPEEDR	|= 	GPIO_OSPEEDR_OSPEED0 	|
						GPIO_OSPEEDR_OSPEED1 	|
						GPIO_OSPEEDR_OSPEED7 	|
						GPIO_OSPEEDR_OSPEED8 	|
						GPIO_OSPEEDR_OSPEED9 	|
						GPIO_OSPEEDR_OSPEED10 	|
						GPIO_OSPEEDR_OSPEED11 	|
						GPIO_OSPEEDR_OSPEED12 	|
						GPIO_OSPEEDR_OSPEED13 	|
						GPIO_OSPEEDR_OSPEED14 	|
						GPIO_OSPEEDR_OSPEED15	;

// 3. Указываем для ножек PE0-PE1, PE7-PE15 альтернативную функцию AF12.

	GPIOE->AFR[0] |= (0xC << GPIO_AFRL_AFSEL0_Pos) |
	                 (0xC << GPIO_AFRL_AFSEL1_Pos) |
	                 (0xC << GPIO_AFRL_AFSEL7_Pos);

	GPIOE->AFR[1]	|= 	(0xC << GPIO_AFRH_AFSEL8_Pos)	|
						(0xC << GPIO_AFRH_AFSEL9_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL10_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL11_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL12_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL13_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL14_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL15_Pos) 	;
//---------------------------------------------------------------------------
//--------------------------КОНЕЦ НАСТРОЙКИ ПОРТА E--------------------------
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//-----------------------------НАСТРОЙКА ПОРТА F-----------------------------
//---------------------------------------------------------------------------

// 1. Настраиваем ножки PF0-PF5, PF11-PF15 как с альтернативной функцией.
	GPIOF->MODER	|= 	GPIO_MODER_MODER0_1 	|
						GPIO_MODER_MODER1_1 	|
						GPIO_MODER_MODER2_1 	|
						GPIO_MODER_MODER3_1 	|
						GPIO_MODER_MODER4_1 	|
						GPIO_MODER_MODER5_1 	|
						GPIO_MODER_MODER11_1 	|
						GPIO_MODER_MODER12_1 	|
						GPIO_MODER_MODER13_1 	|
						GPIO_MODER_MODER14_1 	|
						GPIO_MODER_MODER15_1	;

// 2. Настраиваем ножки PF0-PF5, PF11-PF15 на очень высокую скорость.
	GPIOF->OSPEEDR	|= 	GPIO_OSPEEDR_OSPEED0 	|
						GPIO_OSPEEDR_OSPEED1 	|
						GPIO_OSPEEDR_OSPEED2 	|
						GPIO_OSPEEDR_OSPEED3 	|
						GPIO_OSPEEDR_OSPEED4 	|
						GPIO_OSPEEDR_OSPEED5 	|
						GPIO_OSPEEDR_OSPEED11 	|
						GPIO_OSPEEDR_OSPEED12 	|
						GPIO_OSPEEDR_OSPEED13 	|
						GPIO_OSPEEDR_OSPEED14 	|
						GPIO_OSPEEDR_OSPEED15	;

// 3. Указываем для ножек PF0-PF5, PF11-PF15 альтернативную функцию AF12.

	GPIOF->AFR[0] |=	(0xC << GPIO_AFRL_AFSEL0_Pos) |
						(0xC << GPIO_AFRL_AFSEL1_Pos) |
						(0xC << GPIO_AFRL_AFSEL2_Pos) |
						(0xC << GPIO_AFRL_AFSEL3_Pos) |
						(0xC << GPIO_AFRL_AFSEL4_Pos) |
						(0xC << GPIO_AFRL_AFSEL5_Pos);

	GPIOF->AFR[1]	|=	(0xC << GPIO_AFRH_AFSEL11_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL12_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL13_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL14_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL15_Pos) 	;
//---------------------------------------------------------------------------
//--------------------------КОНЕЦ НАСТРОЙКИ ПОРТА F--------------------------
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//-----------------------------НАСТРОЙКА ПОРТА G-----------------------------
//---------------------------------------------------------------------------

// 1. Настраиваем ножки PG0-PG1, PG4, PG5, PG8, PG15 как с альтернативной функцией.
	GPIOG->MODER	|= 	GPIO_MODER_MODER0_1 	|
						GPIO_MODER_MODER1_1 	|
						GPIO_MODER_MODER4_1 	|
						GPIO_MODER_MODER5_1 	|
						GPIO_MODER_MODER8_1 	|
						GPIO_MODER_MODER15_1	;

// 2. Настраиваем ножки PG0-PG1, PG4, PG5, PG8, PG15 на очень высокую скорость.
	GPIOG->OSPEEDR	|= 	GPIO_OSPEEDR_OSPEED0 	|
						GPIO_OSPEEDR_OSPEED1 	|
						GPIO_OSPEEDR_OSPEED4 	|
						GPIO_OSPEEDR_OSPEED5 	|
						GPIO_OSPEEDR_OSPEED8 	|
						GPIO_OSPEEDR_OSPEED15	;

// 3. Указываем для ножек PG0-PG1, PG4, PG5, PG8, PG15 альтернативную
// функцию AF12.

	GPIOG->AFR[0] |=	(0xC << GPIO_AFRL_AFSEL0_Pos) |
						(0xC << GPIO_AFRL_AFSEL1_Pos) |
						(0xC << GPIO_AFRL_AFSEL4_Pos) |
						(0xC << GPIO_AFRL_AFSEL5_Pos);

	GPIOG->AFR[1]	|=	(0xC << GPIO_AFRH_AFSEL8_Pos) 	|
						(0xC << GPIO_AFRH_AFSEL15_Pos) 	;
//---------------------------------------------------------------------------
//--------------------------КОНЕЦ НАСТРОЙКИ ПОРТА G--------------------------
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
//-----------------------------НАСТРОЙКА ПОРТА H-----------------------------
//---------------------------------------------------------------------------

// 1. Настраиваем ножки PH5-PH7 как с альтернативной функцией.
	GPIOH->MODER	|= 	GPIO_MODER_MODER6_1 	|
						GPIO_MODER_MODER7_1	;
// GPIO_MODER_MODER5_1 	|

// 2. Настраиваем ножки PH5-PH7 на очень высокую скорость.
	GPIOH->OSPEEDR	|= 	GPIO_OSPEEDR_OSPEED6 	|
						GPIO_OSPEEDR_OSPEED7	;
// GPIO_OSPEEDR_OSPEED5 	|

// 3. Указываем для ножек PH5-PH7 альтернативную функцию AF12.

	GPIOH->AFR[0] |=	(0xC << GPIO_AFRL_AFSEL6_Pos) |
						(0xC << GPIO_AFRL_AFSEL7_Pos);
// (0xC << GPIO_AFRL_AFSEL5_Pos) |

//---------------------------------------------------------------------------
//--------------------------КОНЕЦ НАСТРОЙКИ ПОРТА H--------------------------
//---------------------------------------------------------------------------

// Действую по инструкции на стр. 1667 RM.
// Было решено для хранения изображений выбрать банк 2 (см. стр 1610), который
// начинается с адреса 0xD0000000. Это чтобы ненароком не перепутать место во
// внешней памяти с местом внутри МК. Т.е. выбираем целевой банк CTB2, но и CTB1
// тоже придется включить и настроить, иначе ничего не будет работать.

// 1. Меняем в регистре FMC_SDCMR биты CTB1 и CTB2, причем другие биты не меняем.
	FMC_Bank5_6->SDCMR |= FMC_SDCMR_CTB1 | FMC_SDCMR_CTB2;
// Заполняем регистр SDCR1. Многие параметры настроены в соответствии с
// проектом в MX. Сначала очищаем регистр!
	FMC_Bank5_6->SDCR[0] = 0U;
// 2. NC = 8. Оставляем по умолчанию.
// 3. NR = 12.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_NR_0;
// 4. MWID = 16.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_MWID_0;
// 5. NB = 1. Это свойство микросхемы памяти, а не МК.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_NB;
// 6. CAS = 2 memory clock cycles.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_CAS_1;
// 7. WP = 0, т.е. защиту от записи пока не ставим.
// 8. SDCLK = 2 HCLK clock cycles.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_SDCLK_1;
// 9. RBURST = enabled.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_RBURST;
// 10. RPIPE = 2 HCLK clock cycles.
	FMC_Bank5_6->SDCR[0] |= FMC_SDCR1_RPIPE_1;

// Точно также инициализируем регистр SDCR2.
	FMC_Bank5_6->SDCR[1] = 0U;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_NR_0;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_MWID_0;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_NB;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_CAS_1;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_SDCLK_1;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_RBURST;
	FMC_Bank5_6->SDCR[1] |= FMC_SDCR2_RPIPE_1;


// Заполняем регистр SDTR1.Многие параметры настроены в соответствии
// с проектом в MX. Сначала очищаем регистр!
	FMC_Bank5_6->SDTR[0] = 0U;
// 11. TMRD = 2, т.е. 0001.
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TMRD_0;
// 12. TXSR = 7, т.е. 0110.
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TXSR_1 | FMC_SDTR1_TXSR_2;
// 13. TRAS = 4, т.е. 0011.
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TRAS_0 | FMC_SDTR1_TRAS_1;
// 14. TRC = 6, т.е. 0101
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TRC_0 | FMC_SDTR1_TRC_2;
// 15. TWR = 3, т.е. 0010.
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TWR_1;
// 16. TRP = 2, т.е. 0001.
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TRP_0;
// 17. TRCD = 2, т.е. 0001.
	FMC_Bank5_6->SDTR[0] |= FMC_SDTR1_TRCD_0;


// Точно также инициализируем регистр SDTR2.
	FMC_Bank5_6->SDTR[1] = 0U;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TMRD_0;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TXSR_1 | FMC_SDTR1_TXSR_2;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TRAS_0 | FMC_SDTR1_TRAS_1;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TRC_0 | FMC_SDTR1_TRC_2;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TWR_1;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TRP_0;
	FMC_Bank5_6->SDTR[1] |= FMC_SDTR2_TRCD_0;


// 18. Записываем в MODE регистра FMC_SDCMR значение 001, т.е.
// подаем на микросхему памяти тактирование.
// Почему-то просят конфигурировать биты выбора банка.Нне знаю, может
// они сбрасываются как-то, на всякий случй лучше сделать.
	FMC_Bank5_6->SDCMR = (FMC_Bank5_6->SDCMR & ~(7 << FMC_SDCMR_MODE_Pos))
	                   | (1 << FMC_SDCMR_MODE_Pos)
	                   | FMC_SDCMR_CTB1
					   | FMC_SDCMR_CTB2;

// 19. Дальше нужно подождать. Как сказано на стр. 38 даташита на
// память, ждать надо минимум 100 мкс.
	initTIM4();
	resetTIM4();
	while (!(TIM4->SR & TIM_SR_UIF));

// 22. Устанавливаем режим 010 в поле MODE регистра FMC_SDCMR, т.е.
// предварительно заряжаем все банки. И на всякий случай указываем банк 2
// как целевой.
	FMC_Bank5_6->SDCMR = (FMC_Bank5_6->SDCMR & ~(7 << FMC_SDCMR_MODE_Pos))
	                   | (2 << FMC_SDCMR_MODE_Pos)
	                   | FMC_SDCMR_CTB1
					   | FMC_SDCMR_CTB2;

// 23. Дальше нужно в MODE записать 011, т.е. подать на память команду
// автоматического обновления. И настроить биты целевого банка тоже просят.
	FMC_Bank5_6->SDCMR = (FMC_Bank5_6->SDCMR & ~(7 << FMC_SDCMR_MODE_Pos))
	                   | (3 << FMC_SDCMR_MODE_Pos)
	                   | FMC_SDCMR_CTB1
					   | FMC_SDCMR_CTB2;

// 24. В регистре SDCMR нужно установить число команд автоматического
// обновления NRFS. Это значение надо искать в даташите для памяти.
// На стр. 38 даташита на память написано, что должно быть не менее двух
// команд автоматического обновления, но я сделаю 8, как указано в RM.
	FMC_Bank5_6->SDCMR = (FMC_Bank5_6->SDCMR & ~(15 << FMC_SDCMR_NRFS_Pos))
	                   | (8 << FMC_SDCMR_NRFS_Pos);

// 25. Нужно инициализировать поле MRD, т.е. тут должно быть какое-то
// конфигурационное слово. В даташите к памяти это слово имеет отношение к
// LOAD MODE REGISTER (стр. 19).

// Очищаем все биты MRD[11:0] в регистре SDCMR.
// Устанавлиаем значение 000100000 в поле MRD[11:0].
	FMC_Bank5_6->SDCMR = (FMC_Bank5_6->SDCMR & ~(0x1fff << FMC_SDCMR_MRD_Pos))
	                   | (0b000100000 << FMC_SDCMR_MRD_Pos);
// Подаем команду загрузки памяти.
	FMC_Bank5_6->SDCMR = (FMC_Bank5_6->SDCMR & ~(7 << FMC_SDCMR_MODE_Pos))
	                   | (4 << FMC_SDCMR_MODE_Pos)
	                   | FMC_SDCMR_CTB1
					   | FMC_SDCMR_CTB2;

// 26. Далее просят снова инициализировать частоту обновления в
// регситре SDTR2. Но я не буду это пока второй раз делать.
}
