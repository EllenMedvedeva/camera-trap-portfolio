
#ifndef DMA2_H_
#define DMA2_H_

#include "stm32f4xx.h"
#include <stdbool.h>

void initDMA2_DCMI(void);


#define SDRAM_FRAME_1_ADDR	((uint32_t)0xD0000000)	// 0xD0000000– 0xD03FFFFF
#define SDRAM_FRAME_2_ADDR	((uint32_t)0xD0400000)	// 0xD0400000– 0xD07FFFFF

#define	FRAME_WIDTH		1600
#define	FRAME_HEIGHT	1200

#define BYTES_PER_PIX     2
#define LINE_BYTES        (FRAME_WIDTH * BYTES_PER_PIX)   // 1600*2 = 3200 байт в строке.
#define WORDS_PER_LINE    (LINE_BYTES / 4)               // 800 32-битных слов в строке.
#define FRAME_SIZE        (FRAME_WIDTH * FRAME_HEIGHT * BYTES_PER_PIX)


/* --- разделяемые переменные -------------------------------- */
extern uint32_t frame_base;        /* активный буфер */
extern uint16_t cur_line;          /* текущая строка */
extern uint32_t next_line_addr;    /* адрес след. строки */
extern volatile bool frame_ready;  /* флаг: кадр записан */

#define PIXELS     (FRAME_WIDTH * FRAME_HEIGHT)

#define FRAME1_RGB ((uint16_t *)0xD0000000)
#define FRAME1_Y   ((uint8_t  *)0xD0000000)

#define FRAME2_RGB ((uint16_t *)0xD0400000)
#define FRAME2_Y   ((uint8_t  *)0xD0200000)

#define SDRAM_FRAME_Y1_ADDR	((uint32_t)0xD0000000)
#define SDRAM_FRAME_Y2_ADDR	((uint32_t)0xD0200000)

#define IMAGE_SIZE_GRAY    (FRAME_WIDTH * FRAME_HEIGHT)
#define CHUNK_GRAY         500






#endif
