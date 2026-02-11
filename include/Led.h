// Led.h - LED Driver Interface
// Provides interface for LED control operations

#ifndef LED_H
#define LED_H

// Initialize LED module
// Sets up the LED pin as output and turns it off
void ledModuleInit(int pin);

// Turn LED on
void ledModuleOn();

// Turn LED off
void ledModuleOff();

// Toggle LED state (on->off, off->on)
void ledModuleToggle();

// Get current LED state
// Returns: HIGH if LED is on, LOW if LED is off
int ledModuleGetState();

// Check if LED is currently on
// Returns: true if LED is on, false otherwise
bool ledModuleIsOn();

// Check if LED is currently off
// Returns: true if LED is off, false otherwise
bool ledModuleIsOff();

#endif