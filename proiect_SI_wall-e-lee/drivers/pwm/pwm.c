#include "pwm.h"
#include "drivers/timer/timer0.h"
#include "drivers/timer/timer1.h"
#include "drivers/timer/timer2.h"

static uint16_t choose_timer2_prescaler(uint32_t frequency_hz) {
    const uint16_t prescalers[] = {1, 8, 32, 64, 128, 256, 1024};
    uint16_t best_prescaler = 64;
    uint32_t min_diff = 0xFFFFFFFFUL;

    if (frequency_hz == 0) {
        return best_prescaler;
    }

    for (uint8_t i = 0; i < sizeof(prescalers) / sizeof(prescalers[0]); i++) {
        uint32_t actual_freq = F_CPU / ((uint32_t)prescalers[i] * 256UL);
        uint32_t diff = (actual_freq > frequency_hz) ?
                        (actual_freq - frequency_hz) :
                        (frequency_hz - actual_freq);
        if (diff < min_diff) {
            min_diff = diff;
            best_prescaler = prescalers[i];
        }
    }

    return best_prescaler;
}

void PWM_Init(uint8_t port, uint8_t pin, uint32_t frequency_hz) {
    if (port == GPIO_PORTB) {
        if (pin == 1 || pin == 2) {
            // Timer1: Arduino D9 / D10. Not used by this robot because those
            // pins are L298N direction inputs, but kept for the generic driver.
            const uint16_t prescalers[] = {1, 8, 64, 256, 1024};
            uint16_t chosen_prescaler = 0;
            uint16_t top = 0;

            if (frequency_hz == 0) {
                frequency_hz = 1000;
            }

            for (uint8_t i = 0; i < sizeof(prescalers) / sizeof(prescalers[0]); i++) {
                uint32_t temp_top = F_CPU / ((uint32_t)prescalers[i] * frequency_hz) - 1UL;
                if (temp_top < 65536UL) {
                    chosen_prescaler = prescalers[i];
                    top = (uint16_t)temp_top;
                    break;
                }
            }

            if (chosen_prescaler != 0) {
                Timer1_FastPWM_Init(chosen_prescaler, top);
            }
        } else if (pin == 3) {
            // Timer2 OC2A: Arduino D11. Used by L298N ENA.
            Timer2_FastPWM_Init(choose_timer2_prescaler(frequency_hz));
        }
    } else if (port == GPIO_PORTD) {
        if (pin == 3) {
            // Timer2 OC2B: Arduino D3. Available generically, but this robot
            // uses D3 as ultrasonic trigger, so Motor_Init never requests this.
            Timer2_FastPWM_Init(choose_timer2_prescaler(frequency_hz));
        } else if (pin == 6) {
            // Timer0 OC0A: Arduino D6. Used by L298N ENB.
            // Timer0_Init() owns the frequency (~976 Hz) and should already be
            // called by main before Motor_Init().
            DDRD |= (1 << DDD6);
        }
    }
}

void PWM_SetDutyCycle(uint8_t port, uint8_t pin, uint8_t duty) {
    if (port == GPIO_PORTB) {
        if (pin == 1) {
            uint32_t val = ((uint32_t)duty * ICR1) / 255UL;
            Timer1_SetDutyCycleA((uint16_t)val);
        } else if (pin == 2) {
            uint32_t val = ((uint32_t)duty * ICR1) / 255UL;
            Timer1_SetDutyCycleB((uint16_t)val);
        } else if (pin == 3) {
            Timer2_SetDutyCycleA(duty);
        }
    } else if (port == GPIO_PORTD) {
        if (pin == 3) {
            Timer2_SetDutyCycleB(duty);
        } else if (pin == 6) {
            Timer0_SetDutyCycleA(duty);
        }
    }
}

void PWM_Stop(uint8_t port, uint8_t pin) {
    PWM_SetDutyCycle(port, pin, 0);
}
