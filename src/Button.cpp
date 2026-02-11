// Button.cpp - Button Driver Implementation
// Implements button reading with debouncing

#include "Button.h"

// Debounce configuration
#define DEBOUNCE_DELAY 50  // milliseconds

// Internal state - stores the pin number set during initialization
static int buttonPin = -1;

// Internal state variables for debouncing
// These maintain the debouncing state between function calls
static unsigned long lastDebounceTime = 0;  // Last time button state changed
static int lastReading = HIGH;               // Previous raw reading
static int buttonState = HIGH;               // Stable debounced state

// Initialize button module with specified pin
// Configures button pin with INPUT_PULLUP mode
// Pull-up resistor ensures stable HIGH when not pressed
// Parameters:
//   pin - Arduino pin number to use for button
void buttonModuleInit(int pin) {
  buttonPin = pin;
  pinMode(buttonPin, INPUT_PULLUP);
  lastReading = HIGH;
  buttonState = HIGH;
  lastDebounceTime = 0;
  
  Serial.println("[BUTTON] Initialized");
}

// Check if button is pressed with debouncing
// Critical debouncing sequence:
// 1. Read current button state
// 2. If reading changed -> reset debounce timer
// 3. If debounce time elapsed -> update stable state
// 4. Return stable state (not raw reading)
// This prevents false triggers from electrical noise
bool buttonModuleIsPressed() {
  // Read current raw state from button pin
  int reading = digitalRead(buttonPin);

  // If reading changed from last time, reset debounce timer
  // This handles the "bouncing" period when button contacts settle
  if (reading != lastReading) {
    lastDebounceTime = millis();
  }

  // Only update button state if reading has been stable
  // for longer than DEBOUNCE_DELAY
  if ((millis() - lastDebounceTime) > DEBOUNCE_DELAY) {
    if (reading != buttonState) {
      buttonState = reading;
      Serial.print("[BUTTON] ");
      Serial.println(buttonState == LOW ? "Pressed" : "Released");
    }
  }

  // Save current reading for next comparison
  lastReading = reading;
  
  // Button is pressed when state is LOW (INPUT_PULLUP logic)
  return (buttonState == LOW);
}