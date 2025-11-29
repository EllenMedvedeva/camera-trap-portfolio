
#ifndef I2C_H_
#define I2C_H_

#include "stm32f4xx.h"

void initI2C(void);
uint16_t I2C_recieve_phys_reg(uint16_t reg_page, uint8_t reg_address);
void I2C_transmit_phys_reg(uint16_t reg_page, uint8_t reg_address, uint16_t reg_data);
uint16_t I2C_recieve_logic_reg(uint16_t reg_address);
void I2C_transmit_logic_reg(uint16_t reg_address, uint16_t write_data);
void I2C_transmit_check_logic_reg(uint16_t reg_address, uint16_t write_data);

//uint16_t test(uint8_t reg_address);

#endif
