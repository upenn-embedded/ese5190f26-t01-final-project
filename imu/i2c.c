#define F_CPU 16000000UL
#define SCL_CLOCK 1000000L
#include <avr/io.h>
#include <stdint.h>
#include <math.h>
#include "i2c.h"

void i2c_init(uint32_t cpu_freq, uint32_t scl_freq){

    TWSR0 = 0;
    TWBR0 = ((cpu_freq / scl_freq) - 16) / 2;
    TWCR0 = (1 << TWEN);

}

i2c_status_t i2c_start(uint8_t address, uint8_t read){

    TWCR0 = (1<<TWINT)| (1<<TWSTA) | (1<<TWEN); // send start condition

    while (!(TWCR0 & (1<<TWINT))); // wait for TWINT flag set, indicates start condition has been sent

    if ((TWSR0 & 0xF8) != 0x08)
        return I2C_ERROR_START;
    else
        TWDR0 = (address << 1) | read;
}

void i2c_stop(){


}


i2c_status_t i2c_write(uint8_t data){


}

uint8_t i2c_read_ack(){


}

uint8_t i2c_read_nack(){


}

i2c_status_t i2c_read_register(uint8_t address, uint8_t reg, uint8_t *data){


}

i2c_status_t i2c_write_register(uint8_t address, uint8_t reg, uint8_t data){


}

i2c_status_t i2c_read_burst(uint8_t address, uint8_t reg, uint8_t *data, uint8_t length){


}