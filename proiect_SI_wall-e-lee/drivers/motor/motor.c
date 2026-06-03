#include "motor.h"
#include "drivers/gpio/gpio.h"
#include "drivers/pwm/pwm.h"

// Pin mapping copied from the original Arduino sketch:
// enA = D11, in1 = D10, in2 = D9, in3 = D8, in4 = D7, enB = D6.
#define ENA_PORT GPIO_PORTB
#define ENA_PIN  3   // D11 / OC2A
#define ENB_PORT GPIO_PORTD
#define ENB_PIN  6   // D6  / OC0A

#define IN1_PORT GPIO_PORTB
#define IN1_PIN  2   // D10
#define IN2_PORT GPIO_PORTB
#define IN2_PIN  1   // D9

#define IN3_PORT GPIO_PORTB
#define IN3_PIN  0   // D8
#define IN4_PORT GPIO_PORTD
#define IN4_PIN  7   // D7

static uint8_t clamp_speed(int16_t speed) {
    if (speed < 0) {
        speed = -speed;
    }
    if (speed > 255) {
        speed = 255;
    }
    return (uint8_t)speed;
}

void Motor_Init(void) {
    GPIO_Init(IN1_PORT, IN1_PIN, GPIO_OUTPUT);
    GPIO_Init(IN2_PORT, IN2_PIN, GPIO_OUTPUT);
    GPIO_Init(IN3_PORT, IN3_PIN, GPIO_OUTPUT);
    GPIO_Init(IN4_PORT, IN4_PIN, GPIO_OUTPUT);

    // About 1 kHz, equivalent to the Arduino analogWrite use case.
    PWM_Init(ENA_PORT, ENA_PIN, 1000);
    PWM_Init(ENB_PORT, ENB_PIN, 1000);

    Motor_Stop();
}

void Motor_SetLeft(int16_t speed) {
    uint8_t duty = clamp_speed(speed);

    if (speed > 0) {
        GPIO_Write(IN1_PORT, IN1_PIN, GPIO_HIGH);
        GPIO_Write(IN2_PORT, IN2_PIN, GPIO_LOW);
    } else if (speed < 0) {
        GPIO_Write(IN1_PORT, IN1_PIN, GPIO_LOW);
        GPIO_Write(IN2_PORT, IN2_PIN, GPIO_HIGH);
    } else {
        GPIO_Write(IN1_PORT, IN1_PIN, GPIO_LOW);
        GPIO_Write(IN2_PORT, IN2_PIN, GPIO_LOW);
    }

    PWM_SetDutyCycle(ENA_PORT, ENA_PIN, duty);
}

void Motor_SetRight(int16_t speed) {
    uint8_t duty = clamp_speed(speed);

    if (speed > 0) {
        GPIO_Write(IN3_PORT, IN3_PIN, GPIO_HIGH);
        GPIO_Write(IN4_PORT, IN4_PIN, GPIO_LOW);
    } else if (speed < 0) {
        GPIO_Write(IN3_PORT, IN3_PIN, GPIO_LOW);
        GPIO_Write(IN4_PORT, IN4_PIN, GPIO_HIGH);
    } else {
        GPIO_Write(IN3_PORT, IN3_PIN, GPIO_LOW);
        GPIO_Write(IN4_PORT, IN4_PIN, GPIO_LOW);
    }

    PWM_SetDutyCycle(ENB_PORT, ENB_PIN, duty);
}

void Motor_Stop(void) {
    Motor_SetLeft(0);
    Motor_SetRight(0);
}

void Motor_Forward(void) {
    Motor_SetLeft(MOTOR_DEFAULT_SPEED);
    Motor_SetRight(MOTOR_DEFAULT_SPEED);
}

void Motor_Backward(void) {
    Motor_SetLeft(-MOTOR_DEFAULT_SPEED);
    Motor_SetRight(-MOTOR_DEFAULT_SPEED);
}

void Motor_Right(void) {
    // Left wheel forward, right wheel backward: pivot right.
    Motor_SetLeft(MOTOR_DEFAULT_SPEED);
    Motor_SetRight(-MOTOR_DEFAULT_SPEED);
}

void Motor_Left(void) {
    // Left wheel backward, right wheel forward: pivot left.
    Motor_SetLeft(-MOTOR_DEFAULT_SPEED);
    Motor_SetRight(MOTOR_DEFAULT_SPEED);
}
