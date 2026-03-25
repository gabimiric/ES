// Button.cpp - Button driver with software debouncing
//
// MCAL layer: only this file may call Arduino GPIO functions for the button.
// Debug output is intentionally absent to prevent Serial contention in
// a multi-task environment and to maintain a clean HW/SW boundary.

#include "Button.h"

// Ignore state changes shorter than this to filter contact bounce
#define DEBOUNCE_DELAY_MS 50

static int buttonPin = -1;

// Debounce state (persists between calls)
static unsigned long lastDebounceTime = 0;
static int lastReading   = HIGH;
static int buttonState   = HIGH;  // Stable debounced state

// Configure the button pin as INPUT_PULLUP.
// With pull-up: pin reads HIGH when idle, LOW when pressed.
void buttonModuleInit(int pin)
{
  buttonPin  = pin;
  pinMode(buttonPin, INPUT_PULLUP);
  lastReading       = HIGH;
  buttonState       = HIGH;
  lastDebounceTime  = 0;
}

// Returns true if the button is pressed (debounced).
// A state change is accepted only after the signal has been stable
// for DEBOUNCE_DELAY_MS, filtering out contact-bounce noise.
bool buttonModuleIsPressed()
{
  int reading = digitalRead(buttonPin);

  // Any raw change resets the debounce timer
  if (reading != lastReading)
  {
    lastDebounceTime = millis();
  }

  // Accept the new state only after it has been stable long enough
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY_MS)
  {
    if (reading != buttonState)
    {
      buttonState = reading;
    }
  }

  lastReading = reading;

  // INPUT_PULLUP: LOW = pressed
  return (buttonState == LOW);
}
