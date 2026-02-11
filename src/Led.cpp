// Led.cpp - LED Driver Implementation
// Implements LED control functionality

#include "Led.h"
#include <Arduino.h>

// Internal state - stores the pin number set during initialization
static int ledPin = -1;

// Initialize LED module with specified pin
// Stores pin number and configures it as OUTPUT with initial state OFF
// Parameters:
//   pin - Arduino pin number to use for LED
void ledModuleInit(int pin) {
  ledPin = pin;
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  Serial.println("[LED] Initialized");
}

// Turn LED on
// Sets LED pin to HIGH state
void ledModuleOn() {
  digitalWrite(ledPin, HIGH);
  Serial.println("[LED] ON");
}

// Turn LED off
// Sets LED pin to LOW state
void ledModuleOff() {
  digitalWrite(ledPin, LOW);
  Serial.println("[LED] OFF");
}

// Toggle LED state
// Reads current state and inverts it
// Critical sequence: read current state -> invert -> write new state
void ledModuleToggle() {
  int currentState = digitalRead(ledPin);
  digitalWrite(ledPin, !currentState);
  
  Serial.print("[LED] ");
  Serial.println(digitalRead(ledPin) == HIGH ? "ON" : "OFF");
}

// Get current LED state
// Reads the digital value from LED pin
int ledModuleGetState() {
  return digitalRead(ledPin);
}

// Check if LED is on
// Returns true when LED pin is HIGH
bool ledModuleIsOn() {
  return (digitalRead(ledPin) == HIGH);
}

// Check if LED is off
// Returns true when LED pin is LOW
bool ledModuleIsOff() {
  return (digitalRead(ledPin) == LOW);
}