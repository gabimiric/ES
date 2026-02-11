// Button.h - Button Driver Interface
// Provides interface for button input with debouncing

#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

// Initialize button module
// Configures button pin with internal pull-up resistor
void buttonModuleInit(int pin);

// Check if button is currently pressed (debounced)
// Returns: true if button is pressed, false otherwise
// Note: Handles debouncing internally
bool buttonModuleIsPressed();

#endif