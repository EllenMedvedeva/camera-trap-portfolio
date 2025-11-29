#include "dma2.h"

#include "W5500_Inc\socket.h"
#include "W5500_Inc\w5500.h"
#include "W5500_Inc\wizchip_conf.h"

extern uint8_t is_socket_sending(uint8_t sn);
extern void set_socket_sending(uint8_t sn);
extern void clear_socket_sending(uint8_t sn);

uint16_t *dma_frame_addr = 0;
uint16_t dma_total_lines = 0;
uint16_t dma_current_line = 0;
uint8_t  current_sock = 0;

void initDMA2_DCMI(void){
// Последовательность настройки была взята из RM стр. 325.

// 0. Включаем тактирование модуля DMA2.
	RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;

// 1. На всякий случай перед инициализацией выключаем DMA и ждем, пока он выключится.
	DMA2_Stream1->CR &= ~(DMA_SxCR_EN);
	while (DMA2_Stream1->CR & DMA_SxCR_EN);

// Также регистры DMA_LISR и DMA_HISR перед настройкой потока должны быть очищены, но
// эти регистры можно только читать, поэтому очищаем флаги прерываний через DMA_LIFCR.
// DMA_HIFCR не используем, т.к. работаем со стримом 1.
	DMA2->LIFCR = 0x3D << DMA_LIFCR_CFEIF0_Pos;

// 2. В регистре DMA_SxPAR устанавливаем адрес периферийнного порта, т.е. DCMI.
	DMA2_Stream1->PAR  = (uint32_t)&DCMI->DR;

// 3. Запишем в  DMA_SxMA0R начальный адрес SDRAM (пока для первого изображения).
// Важно, что значение этого регистра будет меняться в зависимости он номера передаваемой
// строки, потому что DMA не поддерживает нужное мне количество за раз передаваемых данных.
	DMA2_Stream1->M0AR = SDRAM_FRAME_1_ADDR;

// 4. Записываем в регистр DMA_SxNDTR количество передаваемых элементов.
// По опыту ясно, что при рассчете этого количества надо отталкиваться от ширины поля данных
// SDRAM, т.е. 16 бит. Тогда нужно передать 1600 * 1200 = 1 920 000 элементов, но получается,
// что мы не вмещаемся в ширину регистра DMA_SxNDTR.

// Чат гпт говорит, что FMC сам разбивает слово данных на полуслова, поэтому ширину передаваемых
// данных надо считать как 32 бита. Но тогда получается 480 000 элементов для передачи, т.е.
// мы все равно не влезаем в ширину регистра DMA_SxNDTR.

// Придется организовывать пересылку изображения по строкам.
	DMA2_Stream1->NDTR = WORDS_PER_LINE;

// 5. Конфигурация регистра DMA_SxCR.
	DMA2_Stream1->CR	|=	DMA_SxCR_TEIE
						|	DMA_SxCR_TCIE
						|	DMA_SxCR_MINC
						|	(2 << DMA_SxCR_PSIZE_Pos)
						|	(1 << DMA_SxCR_MSIZE_Pos)
						|	DMA_SxCR_CHSEL_0;


// 6. Включаем прерывания:
    NVIC_SetPriority(DMA2_Stream1_IRQn, 1);
    NVIC_EnableIRQ  (DMA2_Stream1_IRQn);

// 7. Включаем DMA для DCMI:
    DMA2_Stream1->CR |= DMA_SxCR_EN;

}


uint32_t count_dma = 0;

void DMA2_Stream1_IRQHandler(void)
{
    uint32_t isr = DMA2->LISR;

    if (isr & DMA_LISR_TCIF1)
    {
        DMA2->LIFCR = DMA_LIFCR_CTCIF1;

        count_dma++;
        ++cur_line;

        if (cur_line < FRAME_HEIGHT){
            next_line_addr += LINE_BYTES;
            DMA2_Stream1->M0AR = next_line_addr;
            DMA2_Stream1->NDTR = WORDS_PER_LINE;
            DMA2_Stream1->CR  |= DMA_SxCR_EN;
        }else{
        	 count_dma = 0;
        }
        /* если cur_line == FRAME_HEIGHT, поток остаётся выключен:
           DCMI_IRQHandler решит, что делать дальше */
    }

    if (isr & DMA_LISR_TEIF1) {
        DMA2->LIFCR = DMA_LIFCR_CTEIF1;
    }
    if (isr & DMA_LISR_FEIF1) {
    	DMA2->LIFCR = DMA_LIFCR_CFEIF1;
    }
}


void initDMA2_SPI4(void){
// Нам нужен DMA для SPI4_TX, т.е. Stream 4, Channel 4, чтобы не
// использовать Stream 1, который занят под DCMI.

// Последовательность настройки была взята из RM стр. 325.

// 0. Включаем тактирование модуля DMA2.
	RCC->AHB1ENR |= RCC_AHB1ENR_DMA2EN;

// 1. На всякий случай перед инициализацией выключаем DMA и ждем, пока он выключится.
	DMA2_Stream4->CR &= ~(DMA_SxCR_EN);
	while (DMA2_Stream4->CR & DMA_SxCR_EN);

// Также регистры DMA_LISR и DMA_HISR перед настройкой потока должны быть очищены, но
// эти регистры можно только читать, поэтому очищаем флаги прерываний через DMA_HIFCR.
// DMA_LIFCR не используем, т.к. работаем со стримом 4.
	DMA2->HIFCR = 0x3D << DMA_HIFCR_CFEIF4_Pos;

// 2. В регистре DMA_SxPAR устанавливаем адрес периферийнного порта, т.е. SPI4.
	DMA2_Stream4->PAR  = (uint32_t)&SPI4->DR;

// 3. Запишем в  DMA_SxMA0R начальный адрес SDRAM (для второго цветного изображения).
// Важно, что значение этого регистра будет меняться в зависимости он номера передаваемой
// строки, потому что DMA не поддерживает нужное мне количество за раз передаваемых данных.
	DMA2_Stream4->M0AR = SDRAM_FRAME_2_ADDR;

// 4. Записываем в регистр DMA_SxNDTR количество передаваемых элементов.
// По опыту ясно, что при рассчете этого количества надо отталкиваться от ширины поля данных
// SDRAM, т.е. 16 бит. Тогда нужно передать 1600 * 1200 = 1 920 000 элементов, но получается,
// что мы не вмещаемся в ширину регистра DMA_SxNDTR.

// Чат гпт говорит, что FMC сам разбивает слово данных на полуслова, поэтому ширину передаваемых
// данных надо считать как 32 бита. Но тогда получается 480 000 элементов для передачи, т.е.
// мы все равно не влезаем в ширину регистра DMA_SxNDTR.

// Придется организовывать пересылку изображения по строкам.
	DMA2_Stream4->NDTR = WORDS_PER_LINE;

// 5. Конфигурация регистра DMA_SxCR.
	DMA2_Stream4->CR	|=	DMA_SxCR_TEIE
						|	DMA_SxCR_TCIE
						|	DMA_SxCR_MINC
						|	(0 << DMA_SxCR_PSIZE_Pos)
						|	(1 << DMA_SxCR_MSIZE_Pos)
						|	(4 << DMA_SxCR_CHSEL_Pos);


// 6. Включаем прерывания:
	NVIC_SetPriority(DMA2_Stream4_IRQn, 2);
	NVIC_EnableIRQ  (DMA2_Stream4_IRQn);

// 7. Включаем DMA для DCMI:
//	DMA2_Stream4->CR |= DMA_SxCR_EN;

}


void DMA2_Stream4_IRQHandler(void)
{
    uint32_t isr = DMA2->HISR;

    if (isr & DMA_HISR_TCIF4)
    {
        DMA2->HIFCR = DMA_HIFCR_CTCIF4;

        dma_current_line++;
        dma_frame_addr += WORDS_PER_LINE;

        if (dma_current_line < dma_total_lines)
        {
            DMA2_Stream4->M0AR = (uint32_t)dma_frame_addr;
            DMA2_Stream4->NDTR = WORDS_PER_LINE;
            DMA2_Stream4->CR  |= DMA_SxCR_EN;
        }
        else
        {
            // Отметим, что сокет закончил передачу
            //sock_is_sending &= ~(1 << current_sock); // <--- см. ниже
        	clear_socket_sending(current_sock);
        }
    }

    if (isr & DMA_HISR_TEIF4)
    {
        DMA2->HIFCR = DMA_HIFCR_CTEIF4;
    }

    if (isr & DMA_HISR_FEIF4)
    {
        DMA2->HIFCR = DMA_HIFCR_CFEIF4;
    }
}














