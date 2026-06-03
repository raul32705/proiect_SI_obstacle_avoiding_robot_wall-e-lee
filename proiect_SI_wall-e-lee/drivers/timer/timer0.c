#include "timer0.h"

// Timer0 Fast PWM with prescaler 64 overflows every 1024 us at 16 MHz.
static volatile uint32_t system_millis = 0;
static volatile uint16_t system_us_fraction = 0;

void Timer0_Init(void) {
    // Fast PWM mode, TOP = 0xFF. PWM outputs are disconnected until enabled by
    // Timer0_SetDutyCycleA/B, so D5 can still be controlled manually for servo.
    TCCR0A = (1 << WGM01) | (1 << WGM00);
    TCCR0B = 0;
    TCNT0 = 0;
    OCR0A = 0;
    OCR0B = 0;

    // Overflow interrupt drives Millis().
    TIMSK0 = (1 << TOIE0);

    // Prescaler 64 -> ~976 Hz PWM and ~1.024 ms overflow.
    TCCR0B = (1 << CS01) | (1 << CS00);

    sei();
}

ISR(TIMER0_OVF_vect) {
    system_millis++;
    system_us_fraction += 24; // 1024 us overflow = 1 ms + 24 us

    if (system_us_fraction >= 1000) {
        system_us_fraction -= 1000;
        system_millis++;
    }
}

uint32_t Millis(void) {
    uint32_t value;
    uint8_t old_sreg = SREG;
    cli();
    value = system_millis;
    SREG = old_sreg;
    return value;
}

void Timer0_SetDutyCycleA(uint8_t duty) {
    DDRD |= (1 << DDD6); // OC0A / Arduino D6

    if (duty == 0) {
        TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0));
        OCR0A = 0;
        PORTD &= ~(1 << PD6);
    } else if (duty >= 255) {
        TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0));
        OCR0A = 255;
        PORTD |= (1 << PD6);
    } else {
        OCR0A = duty;
        TCCR0A = (TCCR0A & ~(1 << COM0A0)) | (1 << COM0A1);
    }
}

void Timer0_SetDutyCycleB(uint8_t duty) {
    DDRD |= (1 << DDD5); // OC0B / Arduino D5

    if (duty == 0) {
        TCCR0A &= ~((1 << COM0B1) | (1 << COM0B0));
        OCR0B = 0;
        PORTD &= ~(1 << PD5);
    } else if (duty >= 255) {
        TCCR0A &= ~((1 << COM0B1) | (1 << COM0B0));
        OCR0B = 255;
        PORTD |= (1 << PD5);
    } else {
        OCR0B = duty;
        TCCR0A = (TCCR0A & ~(1 << COM0B0)) | (1 << COM0B1);
    }
}
