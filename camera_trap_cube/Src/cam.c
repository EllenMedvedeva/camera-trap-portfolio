#include "cam.h"
#include "tim3.h"
#include "i2c.h"
#include "tim2.h"

void hard_resetCAM(void){

	RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
// Ножка PB5 должна быть настроена на выход.
	GPIOB->MODER |= GPIO_MODER_MODE5_0;
	GPIOB->MODER &= ~(GPIO_MODER_MODE5_1);

	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_0);
	GPIOB->PUPDR &= ~(GPIO_PUPDR_PUPD5_1);

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1"

	initTIM3();
	resetTIM3();
	GPIOB->ODR &= ~GPIO_ODR_OD5;	// Лог. "0"
	while (!(TIM3->SR & TIM_SR_UIF));

	GPIOB->ODR |= GPIO_ODR_OD5;		// Лог. "1"

// Ждем, когда камера будет готова к работе.
	resetTIM3();
	while (!(TIM3->SR & TIM_SR_UIF));

}

void soft_resetCAM(void){
// Алгоритм был взят из большой документации на камеру (стр. 150).
	I2C_transmit_phys_reg(0x0001, 0xC3, 0x0501);
	I2C_transmit_phys_reg(0x0000, 0x0D, 0x0021);
	I2C_transmit_phys_reg(0x0000, 0x0D, 0x0000);

// Ждем, когда камера будет готова к работе.
//	initTIM3();
//	resetTIM3();
//	while (!(TIM3->SR & TIM_SR_UIF));

	initTIM2();
	resetTIM2();
	while (!(TIM2->SR & TIM_SR_UIF));
}


void settingsCAM(void){

//==================================================================================
//===============================НАСТРОЙКА КОНТЕКСТА А==============================
//==================================================================================

	uint16_t val = 2;

//==================================Проверка для РПЗ================================
//	val = test(0x03);
//==================================================================================


// 1. Опытным путем выяснилось, что в регистре seq.cmd сразу после сброса значение 4.
// Запишем seq.cmd = 1, т.е. "do preview".
	I2C_transmit_logic_reg(0xA103, 0x0001);

// Обновимся.
	I2C_transmit_logic_reg(0xA103, 0x0005);




// 2. Установим формат RGB565. mode.output_format_A[5] = 1 (ID=7, Offset=0x7D).
	I2C_transmit_check_logic_reg(0xA77D, 0x0020);

// 3. Установим длину изображения mode.output width_ A = 320 (ID=7, Offset=0x03), R0x16:1.
	I2C_transmit_check_logic_reg(0x2703, 0x0320);

// 4. Установим ширину изображения mode.output height_A = 240 (ID=7, Offset=0x05), R0x17:1.
	I2C_transmit_check_logic_reg(0x2705, 0x0258);

// 5. Обрезка изображения mode.crop_X1_A = 320 (ID=7, Offset=0x29), R0x12:1.
	I2C_transmit_check_logic_reg(0x2729, 0x0320);

// 6. Обрезка изображения  mode.crop_Y1_A = 240 (ID=7, Offset=0x2D), R0x14:1.
	I2C_transmit_check_logic_reg(0x272D, 0x0258);

// 7. Выключим пока JPEG для всех контекстов.
	I2C_transmit_check_logic_reg(0x270B, 0x0030);

// 8. Эта настройка  отвечает за то, чтобы HSYNC была постоянно:
// mode.FIFO_config0_A =  (ID=7, Offset=0x6B), R0x0D:2.
	I2C_transmit_check_logic_reg(0x276B, 0x0067);

// 9. Настраиваем количество АЦП и делители частот:
// mode.FIFO_config1_A = 0х00 (ID=7, Offset=0x6D), R0x0Е:2.
	I2C_transmit_check_logic_reg(0x276D, 0x0101);	// тут должны быть единички! иначе камера не понимает нулей.

// 10. mode.FIFO_config2_A = 0х00 (ID=7, Offset=0x6F), R0x0F:2.
	I2C_transmit_check_logic_reg(0xA76F, 0x0001);	// тут должны быть единички! иначе камера не понимает нулей.

//	while (I2C_recieve_logic_reg(0xA104)!= 3);

//==================================================================================
//===============================НАСТРОЙКА КОНТЕКСТА B==============================
//==================================================================================

// Последовательность настройки взята из Guide стр. 26.
// 1. Выбираем режим видео с регистре seq.captureParams.mode = 2 (ID=1, Offset=0x20)
	I2C_transmit_check_logic_reg(0xA120, 0x0002);

// 2. mode.FIFO_config0_B = 0х0067 (ID=7, Offset=0x72), R0x0D:2.
// Вроде тоже можно по умолчанию оставить.
	I2C_transmit_check_logic_reg(0x2772, 0x0067);

// 3. По идее тут должна быть настройка деления скорости частоты передчи данных от камеры.
// mode.FIFO_config1_B = 0х0101 (ID=7, Offset=0x6D), R0x0Е:2.
	I2C_transmit_check_logic_reg(0x2774, 0x0101);	// тут должны быть единички! иначе камера не понимает нулей.

// 4. mode.FIFO_config2_A = 0х00 (ID=7, Offset=0x6F), R0x0F:2.
	I2C_transmit_check_logic_reg(0xA776, 0x0001);	// тут должны быть единички! иначе камера не понимает нулей.

// 5. mode.out_format_B = 0х20 (ID=7, Offset=0x7Е), R0x97:1, т.е. устанавливаем формат RGB565.
	I2C_transmit_check_logic_reg(0xA77E, 0x0020);

// Короче, тут прикол: прежде чем переходить в контекст В почему-то надо подождать и непонятно, сколько.
// Эксперименты показываю, что надо подождать около 4 секунд при тактировании камеры 8 Мгц.

// Экспериментальным путем выяснилось, что камера готова к смене контекста, когда seq.state
// сменится с 2 на 3, т.е. с Enter Preview на Preview.
	while (I2C_recieve_logic_reg(0xA104)!= 3);

/*
	initTIM2();
	for (int i = 0; i < 200; ++i) {	// 20 * 35 = 700 мс.
		resetTIM2();
		while (!(TIM2->SR & TIM_SR_UIF));
	}
*/

// 6. Далее передаем команду Do Capture, т.е. seq.cmd = 2 (ID=1, Offset=0x03).
	I2C_transmit_logic_reg(0xA103, 0x0002);

// Также можно подождать, пока камера перейдет с Enter Capture на Capture.
	while (I2C_recieve_logic_reg(0xA104)!= 7);

// Какая-то дичь... иногда камера не переходит в контектст В, и исправляется это только
// сбросом питания.

// Задержка между сменой режимов составляет 670 мс.

	initTIM2();
	for (int i = 0; i < 35; ++i) {	// 20 * 35 = 700 мс.
		resetTIM2();
		while (!(TIM2->SR & TIM_SR_UIF));
	}

// Камера иногда тупит и после сброса питания начинает слать большие кадры, поэтому прерывания
// DCMI не работают.

// Также камера иногда не переходит в контекст В... и надо сбрасывать питание, чтоб она
// пришла в себя.



/*
	// 3. Установим длину изображения mode.output width_B = 1600 (ID=7, Offset=0x07), R0x16:1.
	//		I2C_transmit_logic_reg(0x2707, 0x0640);
	// Обновимся.
	//		I2C_transmit_logic_reg(0xA103, 0x0005);

	// 4. Установим ширину изображения mode.output height_B = 1200 (ID=7, Offset=0x09), R0x17:1.
	//		I2C_transmit_logic_reg(0x2709, 0x04B0);
	// Обновимся.
	//		I2C_transmit_logic_reg(0xA103, 0x0005);

	// 5. Обрезка изображения mode.crop_X1_B = 1600 (ID=7, Offset=0x37), R0x12:1.
	//		I2C_transmit_logic_reg(0x2737, 0x0640);
	// Обновимся.
	//		I2C_transmit_logic_reg(0xA103, 0x0005);

	// 6. Обрезка изображения  mode.crop_Y1_B = 1200 (ID=7, Offset=0x3B), R0x14:1.
	//		I2C_transmit_logic_reg(0x273B, 0x04B0);
	// Обновимся.
	//		I2C_transmit_logic_reg(0xA103, 0x0005);

	// 1. mode.FIFO_config0_B = 0х0067 (ID=7, Offset=0x72), R0x0D:2.
	// Вроде тоже можно по умолчанию оставить.
		I2C_transmit_check_logic_reg(0x2772, 0x0067);
	// Обновимся.
	//	I2C_transmit_logic_reg(0xA103, 0x0005);

	// 2. По идее тут должна быть настройка деления скорости частоты передчи данных от камеры.
	// mode.FIFO_config1_B = 0х0101 (ID=7, Offset=0x6D), R0x0Е:2.
		I2C_transmit_check_logic_reg(0x2774, 0x0101);	// тут должны быть единички! иначе камера не понимает нулей.
	// Обновимся.
	//	I2C_transmit_logic_reg(0xA103, 0x0005);

	// 10. mode.FIFO_config2_A = 0х00 (ID=7, Offset=0x6F), R0x0F:2.
		I2C_transmit_check_logic_reg(0xA776, 0x0001);	// тут должны быть единички! иначе камера не понимает нулей.
	// Обновимся.
	//	I2C_transmit_logic_reg(0xA103, 0x0005);

	// 3. mode.out_format_B = 0х20 (ID=7, Offset=0x7Е), R0x97:1, т.е. устанавливаем формат RGB565.
		I2C_transmit_check_logic_reg(0xA77E, 0x0020);
	// Обновимся.
	//	I2C_transmit_logic_reg(0xA103, 0x0005);

	// 4. Пока что устанавливаем фиксированное количество кадров в контексте В.
	// seq.captureParams.numFrames = 70 (ID=1, Offset=0x21).
		I2C_transmit_check_logic_reg(0xA121, 0x0046);
	// Обновимся.
	//	I2C_transmit_logic_reg(0xA103, 0x0005);
		I2C_transmit_check_logic_reg(0x270B, 0x0030);
	// 5. Далее передаем команду Do Capture, т.е. seq.cmd = 2 (ID=1, Offset=0x03).
		I2C_transmit_logic_reg(0xA103, 0x0002);
*/
}




















