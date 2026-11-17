#define F_CPU 16000000UL
#define SCL_CLOCK 100000L
#include <stdint.h>
#include <avr/io.h>
#include <math.h>
#include "imu.h"
#include "drivers/i2c.h"

static uint8_t address;

int IMU_init(uint8_t addr){

    address = addr; // initialize IMU address
    i2c_init(F_CPU, SCL_CLOCK); // initialize I2C with CPU frequency and SCL frequency
   
    uint8_t test;
    i2c_status_t status = i2c_read_register(address, 0x0F, &test); // read WHO_AM_I register
    return printf(status);

}

int IMU_getAll(IMU_Data_t *imu){


}

int16_t IMU_getAccX(void){


}

int16_t IMU_getAccY(void){


}

int16_t IMU_getAccZ(void){


}

int16_t IMU_getGyroX(void){


}

int16_t IMU_getGyroY(void){


}

int16_t IMU_getGyroZ(void){


}

int IMU_checkNewData(void){


}