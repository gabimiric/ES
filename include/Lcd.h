// Lcd.h - 16x2 I2C LCD Driver Interface (PCF8574 I2C backpack, LiquidCrystal_I2C).
//
// 4-pin I2C connection (Wire bus initialised internally by lcdModuleInit):
//   VCC -> 5V
//   GND -> GND
//   SDA -> A4  (UNO hardware I2C)
//   SCL -> A5  (UNO hardware I2C)
//
// Typical I2C address: 0x27 (some modules use 0x3F).

#ifndef LCD_H
#define LCD_H

#include <stdint.h>

// Initialise I2C bus (Wire.begin) and LCD controller.
// Must be called before any other LCD or printf call.
// i2cAddress: PCF8574 backpack address, usually 0x27 or 0x3F.
void lcdModuleInit(uint8_t i2cAddress);

// Clear the display and home the cursor.
void lcdModuleClear(void);

// Move cursor to (col, row). col: 0–15, row: 0–1.
void lcdModuleSetCursor(int col, int row);

// Print a null-terminated string.
void lcdModulePrint(const char *str);

// Print a single character.
// '\n' advances to the start of the next row (wraps row 1 -> row 0).
// '\r' returns to column 0 of the current row.
void lcdModulePrintChar(char c);

#endif
