#include "display.h"
#include "../twi/twi.h"
#include "font.h"
#include <stdlib.h>
#include <avr/pgmspace.h>

void Display_Command(uint8_t cmd) {
    TWI_Start();
    TWI_Write(DISPLAY_I2C_ADDR << 1);
    TWI_Write(0x00); // Co = 0, D/C = 0
    TWI_Write(cmd);
    TWI_Stop();
}

void Display_Data(uint8_t data) {
    TWI_Start();
    TWI_Write(DISPLAY_I2C_ADDR << 1);
    TWI_Write(0x40); // Co = 0, D/C = 1
    TWI_Write(data);
    TWI_Stop();
}

void Display_Init(void) {
    TWI_Init();
    
    // Init sequence
    Display_Command(0xAE); // Display OFF
    Display_Command(0x20); // Set Memory Addressing Mode
    Display_Command(0x00); // Horizontal Addressing Mode
    Display_Command(0x21); // Set Column Address
    Display_Command(0x00);
    Display_Command(0x7F);
    Display_Command(0x22); // Set Page Address
    Display_Command(0x00);
    Display_Command(0x07);
    
    Display_Command(0x81); // Set contrast control
    Display_Command(0xCF);
    
    Display_Command(0xA1); // Set Segment Re-map
    Display_Command(0xC8); // Set COM Output Scan Direction
    
    Display_Command(0xA6); // Set Normal Display
    Display_Command(0xA8); // Set Multiplex Ratio
    Display_Command(0x3F); // 1/64 duty
    
    Display_Command(0xD3); // Set Display Offset
    Display_Command(0x00); // No offset
    
    Display_Command(0xD5); // Set Display Clock Divide Ratio
    Display_Command(0x80); // Default ratio
    
    Display_Command(0xD9); // Set Pre-charge Period
    Display_Command(0xF1); // Default
    
    Display_Command(0xDA); // Set COM Pins Hardware Configuration
    Display_Command(0x12);
    
    Display_Command(0xDB); // Set VCOMH Deselect Level
    Display_Command(0x40);
    
    Display_Command(0x8D); // Charge Pump Setting
    Display_Command(0x14); // Enable charge pump
    
    Display_Command(0xAF); // Display ON
}

void Display_SetCursor(uint8_t col, uint8_t page) {
    Display_Command(0xB0 + page);
    Display_Command(0x00 | (col & 0x0F));
    Display_Command(0x10 | ((col >> 4) & 0x0F));
}

void Display_Clear(void) {
    Display_SetCursor(0, 0);
    for (uint16_t i = 0; i < 1024; i++) {
        Display_Data(0x00);
    }
    Display_SetCursor(0, 0);
}

void Display_PrintChar(char c) {
    if (c < 32 || c > 126) c = 32;
    uint16_t offset = (c - 32) * 5;
    for (uint8_t i = 0; i < 5; i++) {
        Display_Data(pgm_read_byte(&font5x7[offset + i]));
    }
    Display_Data(0x00); // spacing
}

void Display_PrintString(const char *str) {
    while (*str) {
        Display_PrintChar(*str++);
    }
}

static void Display_PrintUnsigned(uint32_t num) {
    char buf[11];
    uint8_t i = 0;

    if (num == 0) {
        Display_PrintChar('0');
        return;
    }

    while (num > 0 && i < sizeof(buf)) {
        buf[i++] = (char)('0' + (num % 10U));
        num /= 10U;
    }

    while (i > 0) {
        Display_PrintChar(buf[--i]);
    }
}

void Display_PrintInt(int num) {
    if (num < 0) {
        Display_PrintChar('-');
        Display_PrintUnsigned((uint32_t)(-num));
    } else {
        Display_PrintUnsigned((uint32_t)num);
    }
}

void Display_PrintUInt32(uint32_t num) {
    Display_PrintUnsigned(num);
}
