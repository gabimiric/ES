// AudioSensor.cpp - LM393 analog audio level sensor driver with filtering.
//
// Reads ADC value from LM393 analog output and applies:
// - Saturation: clamps to 0-1023 range
// - Median filter: removes spike noise (5-sample window)
// - Moving average: smooths the signal (3-sample window)

#include <Arduino.h>
#include "AudioSensor.h"

static bool s_initialized = false;
static uint8_t s_medianIdx = 0;  // Current index in median buffer
static uint8_t s_avgIdx = 0;     // Current index in moving average buffer

void audioSensorInit(void) {
    pinMode(AUDIO_SENSOR_PIN, INPUT);
    s_initialized = true;
    s_medianIdx = 0;
    s_avgIdx = 0;
}

bool audioSensorRead(SensorData_t *data) {
    if (!s_initialized) return false;

    // Read raw ADC value
    int rawValue = analogRead(AUDIO_SENSOR_PIN);
    
    // Saturation: clamp to 0-1023
    if (rawValue < 0) rawValue = 0;
    if (rawValue > 1023) rawValue = 1023;
    
    data->rawAudioCount = rawValue;
    float samples = (float)rawValue;

    // ---- Median Filter (5-element buffer) ----
    // Shift existing values and add new one
    for (int i = 4; i > 0; i--) {
        data->audioMedianBuf[i] = data->audioMedianBuf[i - 1];
    }
    data->audioMedianBuf[0] = samples;
    
    // Create a copy for sorting (median filter sorts)
    float medianBufCopy[5];
    for (int i = 0; i < 5; i++) {
        medianBufCopy[i] = data->audioMedianBuf[i];
    }
    
    // Find median (middle value after sorting)
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (medianBufCopy[i] > medianBufCopy[j]) {
                float tmp = medianBufCopy[i];
                medianBufCopy[i] = medianBufCopy[j];
                medianBufCopy[j] = tmp;
            }
        }
    }
    float medianValue = medianBufCopy[2];

    // ---- Moving Average Filter (3-element buffer) ----
    // Shift existing values and add median-filtered value
    for (int i = 2; i > 0; i--) {
        data->audioAvgBuf[i] = data->audioAvgBuf[i - 1];
    }
    data->audioAvgBuf[0] = medianValue;
    
    // Calculate average
    float avgValue = (data->audioAvgBuf[0] + data->audioAvgBuf[1] + data->audioAvgBuf[2]) / 3.0f;
    
    data->audioLevel = avgValue;
    return true;
}
