#define F_CPU 16000000UL
#define SCL_CLOCK 100000L
#include <avr/io.h>
#include <stdint.h>
#include "i2c.h"

void i2c_init(uint32_t cpu_freq, uint32_t scl_freq){

    TWSR0 = 0;
    TWBR0 = ((cpu_freq / scl_freq) - 16) / 2;
    TWCR0 = (1 << TWEN);

}

// start needs to claim the bus, send the address, and check for ACK/NACK
i2c_status_t i2c_start(uint8_t address, uint8_t read){

    TWCR0 = (1<<TWINT) | (1<<TWSTA) | (1<<TWEN); // pulled from data sheet, sends start condition

    while (!(TWCR0 & (1<<TWINT))); // wait for TWINT flag set, indicates start condition has been sent

    if ((TWSR0 & 0xF8) != 0x08 && (TWSR0 & 0xF8) != 0x10)
        return I2C_ERROR_START;
    
    TWDR0 = (address << 1) | read; // load address and read bit into data register
    TWCR0 = (1<<TWINT) | (1<<TWEN); // clear TWINT to start transmission of address
    while (!(TWCR0 & (1<<TWINT))); // again wait for TWINT flag, while this isn't true, indicates address has been sent and ACK/NACK received
    if ((TWSR0 & 0xF8) == 0x18 || (TWSR0 & 0xF8) == 0x40) // check for ACK from peripheral
        return I2C_OK;
    else if ((TWSR0 & 0xF8) == 0x20 || (TWSR0 & 0xF8) == 0x48) // check for NACK from peripheral
        return I2C_ERROR_ADDR_NACK;
    else
        return I2C_ERROR_ARBITRATION; // if anything unexpected, error out

}

// stop need to send stop condition and release the bus
void i2c_stop(void){

    TWCR0 = (1<<TWINT) | (1<<TWEN) | (1<<TWSTO); // pulled from data sheet, sends stop condition
    while (!(TWCR0 & (1<<TWST0)));
}


// write needs to send data and then check for ACK/NACK
i2c_status_t i2c_write(uint8_t data){


    TWDR0 = data; // load data into data register
    TWCR0 = (1<<TWINT) | (1<<TWEN); // clear TWINT to start transmission of address
    while (!(TWCR0 & (1<<TWINT))); // again wait for TWINT flag, while this isn't true, indicates address has been sent and ACK/NACK received

    if ((TWSR0 & 0xF8) == 0x28) // check for ACK from peripheral
        return I2C_OK;
    else if ((TWSR0 & 0xF8) == 0x30) // check for NACK from peripheral
        return I2C_ERROR_DATA_NACK;
    else
        return I2C_ERROR_ARBITRATION; // if anything unexpected, error out

}

uint8_t i2c_read_ack(void){


}

uint8_t i2c_read_nack(void){


}

i2c_status_t i2c_read_register(uint8_t address, uint8_t reg, uint8_t *data){


}

i2c_status_t i2c_write_register(uint8_t address, uint8_t reg, uint8_t data){


}

i2c_status_t i2c_read_burst(uint8_t address, uint8_t reg, uint8_t *data, uint8_t length){


}