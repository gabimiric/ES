#include <Arduino.h>
#include <stdio.h>
#include "Led.h"

// Redirect printf to Serial
int serial_putchar(char c, FILE* f) {
    Serial.write(c);
    return 0;
}
FILE serial_stdout;

#define LED_PIN 13
char line[64];       // Input buffer
uint8_t pos = 0;     // Current buffer position

void setup() {
    Serial.begin(115200);

    // Bind printf to Serial
    fdev_setup_stream(&serial_stdout, serial_putchar, NULL, _FDEV_SETUP_WRITE);
    stdout = &serial_stdout;

    // Initialize LED module
    ledModuleInit(LED_PIN);

    // Welcome message and prompt
    printf("System started.\n");
    printf("Commands: led on | led off\n> ");
}

void loop() {
    while (Serial.available()) {
        char c = Serial.read();

        // --- Handle Enter key (process command) ---
        if (c == '\n' || c == '\r') {
            Serial.println();
            line[pos] = '\0';
            pos = 0;

            char cmd[16], arg[16];
            // Parse input line (emulates scanf)
            if (sscanf(line, "%15s %15s", cmd, arg) == 2) {
                if (!strcmp(cmd, "led") && !strcmp(arg, "on")) {
                    ledModuleOn();
                    printf("OK: LED ON\n");
                } else if (!strcmp(cmd, "led") && !strcmp(arg, "off")) {
                    ledModuleOff();
                    printf("OK: LED OFF\n");
                } else {
                    printf("Unknown command\n");
                }
            } else {
                printf("Invalid format\n");
            }

            printf("> "); // prompt for next command
            continue;
        }

        // --- Handle Backspace key ---
        if (c == 8 || c == 127) { // ASCII Backspace/Delete
            if (pos > 0) {
                pos--; 
                Serial.write(8);    // move cursor back
                Serial.write(' ');  // erase character visually
                Serial.write(8);    // move cursor back again
            }
            continue;
        }

        // --- Handle normal character input ---
        if (pos < sizeof(line) - 1) {
            line[pos++] = c;
            Serial.write(c); // echo typed character
        }
    }
}
