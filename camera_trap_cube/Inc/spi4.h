
#ifndef SPI4_H_
#define SPI4_H_

#include "stm32f4xx.h"

void initSPI(void);
uint8_t transmit_byte_SPI(uint8_t data);
void transmitSPI(void);

#endif
