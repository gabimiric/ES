// Lcd.cpp - 16x2 I2C LCD Driver Implementation.
//
// Wraps the LiquidCrystal_I2C library (marcoschwartz/LiquidCrystal_I2C).
// Wire.begin() is called inside lcdModuleInit() – callers do not need <Wire.h>.
// UNO I2C pins: SDA -> A4, SCL -> A5.

#include "Lcd.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define LCD_COLS 16
#define LCD_ROWS  2

static LiquidCrystal_I2C *_lcd    = nullptr;
static int                 _curCol = 0;
static int                 _curRow = 0;

void lcdModuleInit(uint8_t i2cAddress) {
    Wire.begin();
    static LiquidCrystal_I2C instance(i2cAddress, LCD_COLS, LCD_ROWS);
    _lcd = &instance;
    _lcd->init();
    _lcd->backlight();
    _lcd->clear();
    _curCol = 0;
    _curRow = 0;
}

void lcdModuleClear(void) {
    if (!_lcd) return;
    _lcd->clear();
    _curCol = 0;
    _curRow = 0;
}

void lcdModuleSetCursor(int col, int row) {
    if (!_lcd) return;
    _curCol = col;
    _curRow = row;
    _lcd->setCursor(col, row);
}

void lcdModulePrint(const char *str) {
    if (!_lcd || !str) return;
    while (*str) lcdModulePrintChar(*str++);
}

void lcdModulePrintChar(char c) {
    if (!_lcd) return;
    if (c == '\n') {
        _curRow = (_curRow + 1) % LCD_ROWS;
        _curCol = 0;
        _lcd->setCursor(_curCol, _curRow);
    } else if (c == '\r') {
        _curCol = 0;
        _lcd->setCursor(_curCol, _curRow);
    } else {
        _lcd->write((uint8_t)c);
        if (++_curCol >= LCD_COLS) {
            _curCol = 0;
            _curRow = (_curRow + 1) % LCD_ROWS;
            _lcd->setCursor(_curCol, _curRow);
        }
    }
}
