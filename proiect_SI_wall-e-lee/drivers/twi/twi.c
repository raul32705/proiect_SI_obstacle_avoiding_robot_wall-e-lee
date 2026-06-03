#include "twi.h"
#include <avr/io.h>

void TWI_Init(void) {
    // Set SCL frequency: F_SCL = F_CPU / (16 + 2 * TWBR * Prescaler)
    // For 16MHz F_CPU and 400kHz I2C: TWBR = 12, Prescaler = 1
    TWSR = 0x00; // Prescaler = 1
    TWBR = 12;   // 400 kHz
    TWCR = (1 << TWEN); // Enable TWI
}

void TWI_Start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

void TWI_Stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

void TWI_Write(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

uint8_t TWI_ReadACK(void) {
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

uint8_t TWI_ReadNACK(void) {
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

uint8_t TWI_GetStatus(void) {
    return (TWSR & 0xF8);
}
