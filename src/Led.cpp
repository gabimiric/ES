// Led.cpp - LED driver implementation.
//
// MCAL layer: the only file allowed to call Arduino GPIO functions for LEDs.
// The application-level functions (ledInit, ledSetState) build on the
// generic pin-level primitives and carry the alert-state logic.

#include "Led.h"
#include <Arduino.h>

// ---- Application-level alert LED control -----------------------------------

void ledInit(void) {
    ledModuleInit(LED_PIN_RED);
    ledModuleInit(LED_PIN_GREEN);
    ledSetState(ALERT_NORMAL);   // start: green on, red off
}

void ledSetState(AlertState_t state) {
    if (state == ALERT_HIGH) {
        ledModuleOn(LED_PIN_RED);
        ledModuleOff(LED_PIN_GREEN);
    } else {
        ledModuleOff(LED_PIN_RED);
        ledModuleOn(LED_PIN_GREEN);
    }
}

// ---- Generic low-level pin control -----------------------------------------

void ledModuleInit(int pin) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void ledModuleOn(int pin) {
    digitalWrite(pin, HIGH);
}

void ledModuleOff(int pin) {
    digitalWrite(pin, LOW);
}

void ledModuleToggle(int pin) {
    digitalWrite(pin, !digitalRead(pin));
}

int ledModuleGetState(int pin) {
    return digitalRead(pin);
}

bool ledModuleIsOn(int pin) {
    return (digitalRead(pin) == HIGH);
}

bool ledModuleIsOff(int pin) {
    return (digitalRead(pin) == LOW);
}
