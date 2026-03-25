// Led.h - LED driver interface.
//
// Hardware Abstraction Layer: all Arduino GPIO calls are confined to Led.cpp.
//
// Two layers:
//   Application level: ledInit() / ledSetState(AlertState_t)
//     – knows about alert states; main.cpp calls these.
//   Generic level: ledModuleInit/On/Off/Toggle/GetState/IsOn/IsOff
//     – pin-level primitives; used internally or for other LEDs.
//
// Pin assignments are defined in Config.h (LED_PIN_RED, LED_PIN_GREEN).

#ifndef LED_H
#define LED_H

#include "Config.h"
#include "SharedData.h"   // AlertState_t

// ---- Application-level alert LED API ---------------------------------------

// Configure both alert LED pins as outputs and set initial state (ALERT_NORMAL).
// Call once from setup().
void ledInit(void);

// Drive both LEDs to reflect the given alert state:
//   ALERT_NORMAL -> GREEN on,  RED off
//   ALERT_HIGH   -> RED on,    GREEN off
void ledSetState(AlertState_t state);

// ---- Generic low-level pin control -----------------------------------------

// Configure the LED pin as output, initially off.
void ledModuleInit(int pin);

void ledModuleOn(int pin);
void ledModuleOff(int pin);
void ledModuleToggle(int pin);

int  ledModuleGetState(int pin);   // Returns HIGH if on, LOW if off
bool ledModuleIsOn(int pin);
bool ledModuleIsOff(int pin);

#endif
