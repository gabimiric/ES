// AudioSensor.h - LM393 analog audio level sensor driver.
//
// Reads analog output from LM393 module, applies signal conditioning:
// - Median filter (removes noise spikes)
// - Moving average (smoothing)
// - Saturation protection
//
// LM393 outputs analog signal 0-5V (ADC 0-1023) representing sound level.
// Lower values = quieter, Higher values = louder
//
// Usage:
//   audioSensorInit()       – call once from setup(), configures ADC pin.
//   audioSensorRead(data)   – reads and filters ADC value, updates audioLevel.
//                             Returns false if read fails.
//   Call audioSensorRead() at desired interval (e.g., 100 ms).

#ifndef AUDIO_SENSOR_H
#define AUDIO_SENSOR_H

#include "Config.h"
#include "SharedData.h"

// Initialize the LM393 audio sensor (configure ADC pin).
// Call once from setup() before the first audioSensorRead().
void audioSensorInit(void);

// Read and filter one ADC sample from the LM393 sensor.
//   data->rawAudioCount – raw ADC value (0-1023)
//   data->audioLevel    – filtered value (median + moving average)
//   data->audioMedianBuf – internal median filter state
//   data->audioAvgBuf   – internal moving average state
// Returns true on success, false if the sensor failed to read.
bool audioSensorRead(SensorData_t *data);

// Helper: Apply median filter to remove spike noise
// Returns the median of the 5-element buffer
static inline float medianFilter(float *buf) {
    // Bubble sort for 5 elements (fast enough)
    for (int i = 0; i < 5; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (buf[i] > buf[j]) {
                float tmp = buf[i];
                buf[i] = buf[j];
                buf[j] = tmp;
            }
        }
    }
    return buf[2];  // middle element
}

// Helper: Apply moving average filter for smoothing
// Returns the average of the 3-element buffer
static inline float movingAverage(float *buf) {
    return (buf[0] + buf[1] + buf[2]) / 3.0f;
}

#endif
