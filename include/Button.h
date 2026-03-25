// Button.h - Button driver interface

#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

// Configure the button pin with internal pull-up resistor
void buttonModuleInit(int pin);

// Returns true if the button is currently pressed (debounced)
bool buttonModuleIsPressed();

#endif