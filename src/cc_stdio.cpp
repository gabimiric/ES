// cc_stdio.cpp - printf routed to the I2C LCD via lcdModulePrintChar().
//
// Format strings are read byte-by-byte from flash (PROGMEM) via pgm_read_byte
// to avoid consuming the AVR's limited SRAM.
// lcdModulePrintChar() handles '\n' as a row advance on the 16x2 display.
//
// halGetMs() wraps millis() so callers do not need <Arduino.h>.

#include "cc_stdio.h"
#include "Lcd.h"     // lcdModulePrintChar
#include <stdarg.h>
#include <stdlib.h>
#include <avr/pgmspace.h>

uint32_t halGetMs(void) {
    return millis();
}

void cc_printf(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    char numBuf[16];
    char c;

    while ((c = (char)pgm_read_byte(fmt++)) != '\0')
    {
        if (c != '%') {
            lcdModulePrintChar(c);
            continue;
        }

        c = (char)pgm_read_byte(fmt++);

        bool longFlag = false;
        if (c == 'l') {
            longFlag = true;
            c = (char)pgm_read_byte(fmt++);
        }

        switch (c)
        {
        case 'd':
            if (longFlag) ltoa(va_arg(args, long), numBuf, 10);
            else          itoa(va_arg(args, int),  numBuf, 10);
            for (char *p = numBuf; *p; p++) lcdModulePrintChar(*p);
            break;

        case 'u':
            if (longFlag) ultoa(va_arg(args, unsigned long), numBuf, 10);
            else          utoa(va_arg(args, unsigned int),   numBuf, 10);
            for (char *p = numBuf; *p; p++) lcdModulePrintChar(*p);
            break;

        case 's': {
            const char *s = va_arg(args, const char *);
            if (s) { while (*s) lcdModulePrintChar(*s++); }
            break;
        }

        case 'c':
            lcdModulePrintChar((char)va_arg(args, int));
            break;

        case '%':
            lcdModulePrintChar('%');
            break;

        default:
            lcdModulePrintChar('%');
            if (longFlag) lcdModulePrintChar('l');
            lcdModulePrintChar(c);
            break;
        }
    }

    va_end(args);
}
