#include "ultrasonic.h"
#include "drivers/gpio/gpio.h"
#include <util/delay.h>

#define TRIG_PORT GPIO_PORTD
#define TRIG_PIN  3
#define ECHO_PORT GPIO_PORTD
#define ECHO_PIN  2

void Ultrasonic_Init(void) {
    GPIO_Init(TRIG_PORT, TRIG_PIN, GPIO_OUTPUT);
    GPIO_Init(ECHO_PORT, ECHO_PIN, GPIO_INPUT);
    GPIO_Write(TRIG_PORT, TRIG_PIN, GPIO_LOW);
}

uint16_t Ultrasonic_GetDistanceCM(void) {
    uint32_t max_wait;
    uint32_t echo_time = 0;
    
    // Trigger pulse (10us)
    GPIO_Write(TRIG_PORT, TRIG_PIN, GPIO_HIGH);
    _delay_us(10);
    GPIO_Write(TRIG_PORT, TRIG_PIN, GPIO_LOW);
    
    // Wait for Echo to go HIGH
    max_wait = 30000;
    while(GPIO_Read(ECHO_PORT, ECHO_PIN) == 0 && max_wait > 0) {
        max_wait--;
    }
    
    if (max_wait == 0) return 400; // Timeout
    
    // Measure Echo length
    max_wait = 240000; // max duration (400cm * 58)
    while(GPIO_Read(ECHO_PORT, ECHO_PIN) == 1 && max_wait > 0) {
        _delay_us(1); // Takes roughly 1 us
        echo_time++;
        max_wait--;
    }
    
    if (max_wait == 0) return 400; // Timeout out of range
    
    uint16_t distance = echo_time / 58;
    return (distance > 400) ? 400 : distance;
}
