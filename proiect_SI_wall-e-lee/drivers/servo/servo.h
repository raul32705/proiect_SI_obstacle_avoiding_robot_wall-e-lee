#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

void Servo_Init(void);

// Angle in degrees (0 to 180)
// wait_time_ms is how long to block while sending pulses
void Servo_Write(uint8_t angle, uint16_t wait_time_ms);

#endif // SERVO_H
