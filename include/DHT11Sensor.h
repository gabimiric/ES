// DHT11Sensor.h - DHT11 digital temperature/humidity sensor driver.
//
// Wraps the Adafruit DHT library.
// All library calls are confined to DHT11Sensor.cpp; callers have no Arduino dependency.
//
// Usage:
//   dht11SensorInit()       – call once from setup(), initializes DHT11 sensor.
//   dht11SensorRead(data)   – reads temperature (blocking ~250 ms), populates 
//                             temperatureC and humidity in *data. 
//                             Returns false if no sensor found or read failed.
//   Call dht11SensorRead() no faster than 2000 ms (DHT11 minimum interval).

#ifndef DHT11_SENSOR_H
#define DHT11_SENSOR_H

#include "Config.h"
#include "SharedData.h"

// Initialize the DHT11 sensor.
// Call once from setup() before the first dht11SensorRead().
void dht11SensorInit(void);

// Trigger one temperature/humidity read and store the result in *data.
//   data->temperatureC – temperature in Celsius (float)
//   data->humidity      – relative humidity in % (float)
// Returns true on success, false if the sensor failed to read.
bool dht11SensorRead(SensorData_t *data);

#endif
