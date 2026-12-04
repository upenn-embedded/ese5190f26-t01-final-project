#ifndef ISR_H_
#define ISR_H_

extern volatile uint8_t tiltFlag;

void mcu_int1_init();
void tilt_recovery();

#endif