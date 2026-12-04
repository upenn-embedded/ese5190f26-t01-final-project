#define F_CPU 16000000UL
#define SCL_CLOCK 400000L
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
    if (status != I2C_OK || test != 0x6C)
        return 1;

    i2c_status_t accelerometer = i2c_write_register(address, 0x10, 0x40); // set accelerometer to +-2g
    if (accelerometer != I2C_OK)
        return accelerometer;
    i2c_status_t gyroscope = i2c_write_register(address, 0x11, 0x40); // set gyroscope to +-250 dps
    if (gyroscope != I2C_OK)
        return gyroscope;

    int int1_status = IMU_int1_init();
    if (int1_status != 0)
        return int1_status;

    return 0;

}

int IMU_getAll(IMU_Data_t *imu){

    // accelerometer low and high data bytes
    i2c_status_t accelerometer = i2c_read_burst(address, 0x28, (uint8_t *)imu, 6);
    if (accelerometer != I2C_OK)
        return accelerometer;
    
    // gyroscope low and high data bytes
    i2c_status_t gyroscope = i2c_read_burst(address, 0x22, (uint8_t *)imu + 6, 6);
    if (gyroscope != I2C_OK)
        return gyroscope;

    return 0;

}

/*
relevant registers: 
- TAP_CFGO 0x56 LIR, pin stays high until interrupt acknowledged, bit 0
- TAP_CFG2 0x58, enables interrupts, bit 8
- TAP_THS_6D 0x59, free fall detector register, 70 degree threshold sets bits 6:5
- MD1_CFG 0x5E, routes interrupt to int1 pin of MCU, bit 3
- D6D_SRC 0x1D, read off status report
*/
int IMU_int1_init(void){

    uint8_t cfg0;
    i2c_status_t tap_cfg0 = i2c_read_register(address, 0x56, &cfg0);
    if (tap_cfg0 != I2C_OK)
        return tap_cfg0;

    cfg0 |= (1 << 6) | (1 << 0);
    tap_cfg0 = i2c_write_register(address, 0x56, cfg0);
    if (tap_cfg0 != I2C_OK)
        return tap_cfg0;

    uint8_t cfg2;
    i2c_status_t tap_cfg2 = i2c_read_register(address, 0x58, &cfg2);
    if (tap_cfg2!= I2C_OK)
        return tap_cfg2;
    
    cfg2 |= (1U << 7);
    tap_cfg2 = i2c_write_register(address, 0x58, cfg2);
    if (tap_cfg2 != I2C_OK)
        return tap_cfg2;

    uint8_t ths_6d;
    i2c_status_t tap_ths_6d = i2c_read_register(address, 0x59, &ths_6d);
    if (tap_ths_6d != I2C_OK)
        return tap_ths_6d;

    // datasheet recommended clearing these two bits first
    ths_6d &= ~(0b11 << 5);
    ths_6d |= (0b11 << 5);
    tap_ths_6d = i2c_write_register(address, 0x59, ths_6d);
    if (tap_ths_6d != I2C_OK)
        return tap_ths_6d;

    uint8_t cfg;
    i2c_status_t md1_cfg = i2c_read_register(address, 0x5E, &cfg);
    if (md1_cfg != I2C_OK)
        return md1_cfg;

    cfg |= (1U << 2);
    md1_cfg = i2c_write_register(address, 0x5E, cfg);
    if (md1_cfg != I2C_OK)
        return md1_cfg;

    uint8_t src;
    i2c_status_t d6d_src = i2c_read_register(address, 0x1D, &src);
    if (d6d_src != I2C_OK)
        return d6d_src;

    return 0;
}

// helper functions but we don't actually need these for our IMU
int16_t IMU_getAccX(void){

    // same structure as checking if we're reading the correct register from IMU_init. Need to set a variable to hold the low and high bytes 
    // and then check the status of each register read. If either fails, return the error code. If both succeed, combine the two bytes into 
    // a 16 bit integer and return it
    uint8_t ax_low, ax_high;
    i2c_status_t ax_status_low = i2c_read_register(address, 0x28, (uint8_t *)&ax_low);
    if (ax_status_low != I2C_OK)
        return ax_status_low;
    i2c_status_t ax_status_high = i2c_read_register(address, 0x29, (uint8_t *)&ax_high);
    if (ax_status_high != I2C_OK)
        return ax_status_high;

    return (int16_t)((ax_high << 8) | ax_low); // combine high and low bytes into 16 bit integer
}

int16_t IMU_getAccY(void){

    uint8_t ay_low, ay_high;
    i2c_status_t ay_status_low = i2c_read_register(address, 0x2A, (uint8_t *)&ay_low);
    if (ay_status_low != I2C_OK)
        return ay_status_low;
    i2c_status_t ay_status_high = i2c_read_register(address, 0x2B, (uint8_t *)&ay_high);
    if (ay_status_high != I2C_OK)
        return ay_status_high;

    return (int16_t)((ay_high << 8) | ay_low);

}

int16_t IMU_getAccZ(void){

    uint8_t az_low, az_high;
    i2c_status_t az_status_low = i2c_read_register(address, 0x2C, (uint8_t *)&az_low);
    if (az_status_low != I2C_OK)
        return az_status_low;
    i2c_status_t az_status_high = i2c_read_register(address, 0x2D, (uint8_t *)&az_high);
    if (az_status_high != I2C_OK)
        return az_status_high;

    return (int16_t)((az_high << 8) | az_low);

}

// same structure as accelerometer functions just with gyroscope registers
int16_t IMU_getGyroX(void){

    uint8_t gx_low, gx_high;
    i2c_status_t gx_status_low = i2c_read_register(address, 0x22, (uint8_t *)&gx_low);
    if (gx_status_low != I2C_OK)
        return gx_status_low;
    i2c_status_t gx_status_high = i2c_read_register(address, 0x23, (uint8_t *)&gx_high);
    if (gx_status_high != I2C_OK)
        return gx_status_high;

    return (int16_t)((gx_high << 8) | gx_low);

}

int16_t IMU_getGyroY(void){

    uint8_t gy_low, gy_high;
    i2c_status_t gy_status_low = i2c_read_register(address, 0x24, (uint8_t *)&gy_low);
    if (gy_status_low != I2C_OK)
        return gy_status_low;
    i2c_status_t gy_status_high = i2c_read_register(address, 0x25, (uint8_t *)&gy_high);
    if (gy_status_high != I2C_OK)
        return gy_status_high;

    return (int16_t)((gy_high << 8) | gy_low);

}

int16_t IMU_getGyroZ(void){

    uint8_t gz_low, gz_high;
    i2c_status_t gz_status_low = i2c_read_register(address, 0x26, (uint8_t *)&gz_low);
    if (gz_status_low != I2C_OK)
        return gz_status_low;
    i2c_status_t gz_status_high = i2c_read_register(address, 0x27, (uint8_t *)&gz_high);
    if (gz_status_high != I2C_OK)
        return gz_status_high;

    return (int16_t)((gz_high << 8) | gz_low);

}