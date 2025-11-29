
#ifndef FMC_H_
#define FMC_H_

#include "stm32f4xx.h"

void initFMC(void);

#define SDRAM_BANK_ADDR     ((uint32_t)0xD0000000)
#define WRITE_READ_ADDR     ((uint32_t)0x0800)

#endif
