#ifndef I2C_STM32F407_H
#define I2C_STM32F407_H

#include <stdint.h>
#include <stm32f4xx.h>

/*
  I2C1 pins:
   PB6 = I2C1_SCL (AF4, open-drain, external pull-up)
   PB7 = I2C1_SDA (AF4, open-drain, external pull-up)
 */

#define MY_I2C_TIMEOUT_MS   100U
int  my_i2c_init(void);
int  my_i2c_start(void);                
void my_i2c_stop(void);                 
int  my_i2c_write_address(uint8_t seven_bit_address, uint8_t read);
int  my_i2c_write_data(uint8_t data);
int  my_i2c_write_register_address(uint8_t reg);
int  my_i2c_read_bytes(uint8_t *data, uint32_t length);

#endif
