// This file demonstrates using the libraries for IMU over I2C.

#define F_CPU 16000000UL

#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "imu.h"
#include "drivers/uart.h"
#include "drivers/i2c.h"
#include <math.h>
#include "drivers/usart1.h"
#include "onboard_imu.h"

#define IMU_ADDR 0x6B
//store the 6 measurements
int16_t State[6];
//store the orientation
float orientation[2];
//store angular velocity
float angularVelocity[3];

// IMU function to grab our x, y, and z accelerometer data as well as our x, y, z gyroscope data
int initialized_IMU(void)
{
    printf("Starting IMU test\r\n");

    int init_status = IMU_init(IMU_ADDR);

    printf("IMU_init returned\r\n");

    if (init_status != 0)
    {
       printf("IMU initialization failed\r\n");
        return 1;
    }

    printf("IMU initialized successfully\r\n");

    return 0;
}

void readIMU(void)
// can pull all imu data in one burst
{   
    IMU_Data_t imu;
    int status = IMU_getAll(&imu); // check that imu data is not garbage
    if (status != 0)
        return; // if it is just return

    // store accelerometer data
    State[0] = imu.acc_x;
    State[1] = imu.acc_y;
    State[2] = imu.acc_z;

    // store gyroscope data
    State[3] = imu.gyro_x;
    State[4] = imu.gyro_y;
    State[5] = imu.gyro_z;

   // printf("ACC  X: %d Y: %d Z: %d\r\n", State[0],State[1],State[2]);
   // printf("GYRO X: %d Y: %d Z: %d\r\n", State[3],State[4],State[5]);
}

void Orientation(void)
{
    // Get accelerometer data from State vector
    float ax =(float)State[0];
    float ay =(float)State[1];
    float az =(float)State[2];

    // Calculate pitch
    orientation[0] = atan2f(-ax, sqrtf(ay*ay + az*az))* 180.0f / 3.14159f;

    // Calculate roll
    orientation[1] = atan2f(ay,az)* 180.0f / 3.14159f;


    // printf("Pitch: %d degrees\r\n", (int)orientation[0]);
    // printf("Roll: %d degrees\r\n", (int)orientation[1]);
}
void AngularVelocity(void)
{
    //i found this sensitivity by looking through the gyroscope config in i2c.h and the datasheet
    //= an increase of "1" =.00875 degrees per second
    float sensitivity = 0.00875f;

    angularVelocity[0] = State[3]* sensitivity;
    angularVelocity[1] = State[4]* sensitivity;
    angularVelocity[2] = State[5]* sensitivity;

    // Display angular velocity
   // printf("Angular Velocity X: %d deg/s\r\n",(int)angularVelocity[0]);
    // printf("Angular Velocity Y: %d deg/s\r\n",(int)angularVelocity[1]);
    printf("Angular Velocity Z: %d deg/s\r\n",(int)angularVelocity[2]);
}

// read d6d_src register
int IMU_read_d6d_src(uint8_t *src){

    return i2c_read_register(IMU_ADDR, 0x1D, src);
}

void sendIMUdata(void)

{char message[50];

    int pitch =(int)orientation[0];
    int roll =(int)orientation[1];

sprintf(message, "Pitch:%d Roll:%d\r\n", pitch, roll);
printf("%s", message);
    usart1_sendString(message);
}
