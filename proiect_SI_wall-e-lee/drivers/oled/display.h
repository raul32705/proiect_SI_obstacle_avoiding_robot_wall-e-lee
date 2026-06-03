#ifndef DISPLAY_H
#define DISPLAY_H

#include <stdint.h>

#define DISPLAY_I2C_ADDR 0x3C

void Display_Init(void);
void Display_Command(uint8_t cmd);
void Display_Data(uint8_t data);
void Display_SetCursor(uint8_t col, uint8_t page);
void Display_Clear(void);
void Display_PrintChar(char c);
void Display_PrintString(const char *str);
void Display_PrintInt(int num);
void Display_PrintUInt32(uint32_t num);

#endif // DISPLAY_H
