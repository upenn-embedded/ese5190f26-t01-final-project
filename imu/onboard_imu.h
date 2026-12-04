#ifndef ONBOARD_IMU_H_
#define ONBOARD_IMU_H_

// make orientation array available to other scripts
extern float orientation[2];

int initialized_IMU();
void readIMU(void);
void Orientation(void);
void AngularVelocity(void);
void sendIMUdata(void);
int IMU_read_d6d_src(uint8_t *src);

#endif