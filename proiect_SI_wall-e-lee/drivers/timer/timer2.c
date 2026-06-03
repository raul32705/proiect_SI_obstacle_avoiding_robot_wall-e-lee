#include "timer2.h"

void Timer2_FastPWM_Init(uint16_t prescaler) {
    // Fast PWM Mode 3, TOP = 0xFF. Channel outputs are enabled only when their
    // duty setter is called, so initializing D11/OC2A does not steal D3/OC2B.
    uint8_t channel_bits = TCCR2A & ((1 << COM2A1) | (1 << COM2A0) |
                                    (1 << COM2B1) | (1 << COM2B0));
    TCCR2A = channel_bits | (1 << WGM21) | (1 << WGM20);

    uint8_t cs_bits = 0;
    switch (prescaler) {
        case 1:    cs_bits = (1 << CS20); break;
        case 8:    cs_bits = (1 << CS21); break;
        case 32:   cs_bits = (1 << CS21) | (1 << CS20); break;
        case 64:   cs_bits = (1 << CS22); break;
        case 128:  cs_bits = (1 << CS22) | (1 << CS20); break;
        case 256:  cs_bits = (1 << CS22) | (1 << CS21); break;
        case 1024: cs_bits = (1 << CS22) | (1 << CS21) | (1 << CS20); break;
        default:   cs_bits = (1 << CS22); break; // default /64 ~= 976 Hz
    }

    TCCR2B = cs_bits;
}

void Timer2_SetDutyCycleA(uint8_t duty) {
    DDRB |= (1 << DDB3); // OC2A / Arduino D11

    if (duty == 0) {
        TCCR2A &= ~((1 << COM2A1) | (1 << COM2A0));
        OCR2A = 0;
        PORTB &= ~(1 << PB3);
    } else if (duty >= 255) {
        TCCR2A &= ~((1 << COM2A1) | (1 << COM2A0));
        OCR2A = 255;
        PORTB |= (1 << PB3);
    } else {
        OCR2A = duty;
        TCCR2A = (TCCR2A & ~(1 << COM2A0)) | (1 << COM2A1);
    }
}

void Timer2_SetDutyCycleB(uint8_t duty) {
    DDRD |= (1 << DDD3); // OC2B / Arduino D3

    if (duty == 0) {
        TCCR2A &= ~((1 << COM2B1) | (1 << COM2B0));
        OCR2B = 0;
        PORTD &= ~(1 << PD3);
    } else if (duty >= 255) {
        TCCR2A &= ~((1 << COM2B1) | (1 << COM2B0));
        OCR2B = 255;
        PORTD |= (1 << PD3);
    } else {
        OCR2B = duty;
        TCCR2A = (TCCR2A & ~(1 << COM2B0)) | (1 << COM2B1);
    }
}

void Timer2_Stop(void) {
    TCCR2B &= ~((1 << CS22) | (1 << CS21) | (1 << CS20));
}
