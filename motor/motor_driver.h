#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

// Which fin pair to command: pitch fins are on OCR1A (PB1), roll fins on OCR1B (PB2)
typedef enum {
    FIN_PITCH = 0,
    FIN_ROLL  = 1
} fin_pair_t;

void pwm_init();
void imu_pwm();
void sendADCdata();

// Command the selected fin pair to an angle in degrees (-45 .. +45, clamped)
void set_fin_angle(float angle, fin_pair_t pair);
void initialize_fins();

#endif
