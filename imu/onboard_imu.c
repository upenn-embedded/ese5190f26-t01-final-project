// This file demonstrates using the libraries for IMU over I2C.

#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "imu.h"
#include "uart.h"
#include "i2c.h"

#define IMU_ADDR 0x6B

// IMU function to grab our x, y, and z accelerometer data as well as our x, y, z gyroscope data
int initialized_IMU(void){
    
    uart_init();
    printf("Starting IMU test\r\n");

    int init_status = IMU_init(IMU_ADDR);
    if (init_status != 0) {
        printf("IMU initialization failed\r\n");
        while (1) {
            _delay_ms(500);
        }
    }
    printf("IMU initialized successfully\r\n");
    
    while (1){
    
        int16_t ax = IMU_getAccX();
        int16_t ay = IMU_getAccY();
        int16_t az = IMU_getAccZ();

        int16_t gx = IMU_getGyroX();
        int16_t gy = IMU_getGyroY();
        int16_t gz = IMU_getGyroZ();
        
        printf("---- Individual Reads ----\r\n");
        printf("ACC  X: %d Y: %d Z: %d\r\n", ax, ay, az);
        printf("GYRO X: %d Y: %d Z: %d\r\n", gx, gy, gz);
        
        _delay_ms(20); // delay time between measurements
    }
    return 0;
}