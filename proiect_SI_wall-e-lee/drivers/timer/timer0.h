#ifndef TIMER0_H
#define TIMER0_H

#include <stdint.h>
#include <avr/io.h>
#include <avr/interrupt.h>

/**
 * @brief Initialize Timer0 for the project system tick and optional PWM on D6/D5.
 *
 * Timer0 is configured in Fast PWM mode with prescaler 64. This keeps a
 * millis-like overflow tick and also allows PWM on OC0A / Arduino D6, which is
 * needed by the L298N ENB pin from the original Arduino sketch.
 */
void Timer0_Init(void);

/**
 * @brief Get milliseconds elapsed since startup.
 */
uint32_t Millis(void);

/**
 * @brief Set duty cycle on OC0A / Arduino D6 / PD6.
 *
 * @param duty 0..255, same scale as Arduino analogWrite().
 */
void Timer0_SetDutyCycleA(uint8_t duty);

/**
 * @brief Set duty cycle on OC0B / Arduino D5 / PD5.
 *
 * Not used by this robot because D5 is the servo signal pin, but kept here for
 * completeness. Do not use this while the software servo driver owns D5.
 */
void Timer0_SetDutyCycleB(uint8_t duty);

#endif // TIMER0_H
