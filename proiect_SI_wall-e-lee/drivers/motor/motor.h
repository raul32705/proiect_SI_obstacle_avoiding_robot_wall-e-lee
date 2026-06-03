#ifndef MOTOR_H
#define MOTOR_H

#include <stdint.h>

#define MOTOR_DEFAULT_SPEED 200

void Motor_Init(void);
void Motor_SetLeft(int16_t speed);
void Motor_SetRight(int16_t speed);
void Motor_Forward(void);
void Motor_Backward(void);
void Motor_Left(void);
void Motor_Right(void);
void Motor_Stop(void);

#endif // MOTOR_H
