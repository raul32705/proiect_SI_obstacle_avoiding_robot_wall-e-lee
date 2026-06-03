#include "servo.h"
#include "drivers/gpio/gpio.h"
#include <util/delay.h>

#define SERVO_PORT GPIO_PORTD
#define SERVO_PIN  5

void Servo_Init(void) {
    GPIO_Init(SERVO_PORT, SERVO_PIN, GPIO_OUTPUT);
    GPIO_Write(SERVO_PORT, SERVO_PIN, GPIO_LOW);
}

void Servo_Write(uint8_t angle, uint16_t wait_time_ms) {
    if (angle > 180) angle = 180;
    
    // SG90 pulse width: ~500us for 0 deg, ~2400us for 180 deg
    uint16_t pulse_us = 500 + (uint16_t)angle * 10;
    
    uint16_t iterations = wait_time_ms / 20; 
    if (iterations == 0) iterations = 1;

    for (uint16_t i = 0; i < iterations; i++) {
        GPIO_Write(SERVO_PORT, SERVO_PIN, GPIO_HIGH);
        
        for (uint16_t j = 0; j < pulse_us / 10; j++) {
            _delay_us(10);
        }
        
        GPIO_Write(SERVO_PORT, SERVO_PIN, GPIO_LOW);
        
        // Off time is roughly 20ms minus pulse (which is max 2.5ms)
        // 18ms is a safe generic off time for 50Hz
        _delay_ms(18);
    }
}
