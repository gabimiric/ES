// cc_stdio.h - printf routed to the I2C LCD via lcdModulePrintChar().
//
// Format strings are kept in flash (PROGMEM) via PSTR() to save SRAM.
// The printf() macro wraps every string literal automatically.
//
// Output goes to the LCD. Call lcdModuleInit() from setup() before
// the first printf so the LCD is ready to receive characters.
//
// Named cc_stdio (not stdio) to avoid shadowing the system <stdio.h> header,
// which the Arduino framework includes internally.

#ifndef CC_STDIO_H
#define CC_STDIO_H

#include <Arduino.h>
#include <avr/pgmspace.h>
#include <stdlib.h>
#include <stdint.h>

// Returns elapsed milliseconds since boot (wraps at ~49 days).
// Abstracts millis() so callers do not need <Arduino.h>.
uint32_t halGetMs(void);

// Internal function – do not call directly; use the printf macro below.
void cc_printf(const char *fmt, ...);

// Wraps the format string in PSTR() so it lives in flash.
// Supports: %d, %u, %ld, %lu, %s, %c, %%
#define printf(fmt, ...) cc_printf(PSTR(fmt), ##__VA_ARGS__)

#endif
