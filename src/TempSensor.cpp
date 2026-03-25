// DHT11Sensor.cpp - DHT11 digital temperature/humidity sensor driver.
//
// Wraps Adafruit DHT library.
// All library calls are confined here; no layer above has a direct library dependency.

#include "DHT11Sensor.h"
#include <DHT.h>

static DHT s_dht(DHT11_PIN, DHT11);
static bool s_initialized = false;

void dht11SensorInit(void) {
    s_dht.begin();
    s_initialized = true;
}

bool dht11SensorRead(SensorData_t *data) {
    if (!s_initialized) return false;

    float h = s_dht.readHumidity();
    float t = s_dht.readTemperature();
    
    // Check if any reads failed and exit early (to try again).
    if (isnan(h) || isnan(t)) {
        return false;
    }

    data->temperatureC = t;
    data->humidity = h;
    data->rawCount = (int)(t * 16.0f);  // 1/16 °C units (for compatibility)
    return true;
}
