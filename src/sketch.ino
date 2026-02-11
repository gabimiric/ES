// sketch.ino - Main Application
// LED toggle application - toggle LED with each button press
// Uses modular driver architecture

#include "Led.h"
#include "Button.h"

// Hardware configuration
const int ledPin = 13;
const int buttonPin = 2;

// Application state
// Tracks previous button state to detect press events
bool lastButtonState = false;

void setup() {
  Serial.begin(9600);
  
  // Initialize hardware modules with specified pins
  ledModuleInit(ledPin);
  buttonModuleInit(buttonPin);
}

void loop() {
  // Read current button state (debounced)
  bool currentButtonState = buttonModuleIsPressed();
  
  // Detect button press event (rising edge)
  // Toggle LED only on transition from not pressed to pressed
  if (currentButtonState && !lastButtonState) {
    ledModuleToggle();
  }
  
  // Save current state for next iteration
  lastButtonState = currentButtonState;
}