#ifndef TWI_H
#define TWI_H

#include <stdint.h>

void TWI_Init(void);
void TWI_Start(void);
void TWI_Stop(void);
void TWI_Write(uint8_t data);
uint8_t TWI_ReadACK(void);
uint8_t TWI_ReadNACK(void);
uint8_t TWI_GetStatus(void);

#endif // TWI_H
