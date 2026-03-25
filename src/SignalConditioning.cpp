// SignalConditioning.cpp - Binary signal conditioning: hysteresis + debounce.
//
// Temperature state machine:
//               temp > THRESHOLD_HIGH_C (26°C)              temp < THRESHOLD_LOW_C (24°C)
//   [HYST_BELOW] ------( debounce OK )-----> [HYST_ABOVE] ------( debounce OK )-----> [HYST_BELOW]
//
// Audio state machine:
//               audio > AUDIO_THRESHOLD_HIGH_ADC (500)   audio < AUDIO_THRESHOLD_LOW_ADC (300)
//   [HYST_BELOW] ------( debounce OK )-----> [HYST_ABOVE] ------( debounce OK )-----> [HYST_BELOW]
//   (Quiet)                                  (Alert: Loud)
//
//   While a transition is in progress, debounceCounter increments each call.
//   A sample that does NOT keep pushing in the same direction resets it to 0.
//   Only after DEBOUNCE_COUNT consecutive confirming calls does the state flip.
//
// Pure logic module – no hardware calls. Caller is responsible for
// driving LEDs after each call (e.g. ledSetState(data->alertState)).

#include "SignalConditioning.h"

void conditioning_update(SensorData_t *data)
{
    // Retain state across calls
    static HysteresisState_t hystState = HYST_BELOW;
    static uint8_t debounceCounter = 0;
    static AlertState_t alertState = ALERT_NORMAL;

    float temp = data->temperatureC;

    // --- Hysteresis + debounce FSM -----------------------------------------
    bool goingAbove = (hystState == HYST_BELOW) && (temp > THRESHOLD_HIGH_C);
    bool goingBelow = (hystState == HYST_ABOVE) && (temp < THRESHOLD_LOW_C);

    if (goingAbove || goingBelow)
    {
        debounceCounter++;
        if (debounceCounter >= DEBOUNCE_COUNT)
        {
            debounceCounter = 0;
            if (goingAbove)
            {
                hystState = HYST_ABOVE;
                alertState = ALERT_HIGH;
            }
            else
            {
                hystState = HYST_BELOW;
                alertState = ALERT_NORMAL;
            }
        }
    }
    else
    {
        debounceCounter = 0; // No persistent transition – reset
    }

    // --- Write results back into shared struct -----------------------------
    data->alertState = alertState;
    data->hystState = hystState;
    data->debounceCounter = debounceCounter;
    // LED update is handled by the caller via ledSetState(data->alertState).
}

void audioConditioning_update(SensorData_t *data)
{
    // Retain state across calls
    static HysteresisState_t hystState = HYST_BELOW;
    static uint8_t debounceCounter = 0;
    static AlertState_t alertState = ALERT_NORMAL;

    float audioLevel = data->audioLevel;

    // --- Hysteresis + debounce FSM -----------------------------------------
    // HYST_BELOW = in quiet zone (audio level <= 300)
    // HYST_ABOVE = in loud zone (audio level > 500)
    //
    // Alert is HIGH when audio is ABOVE the high threshold (loud detected)
    // Alert is NORMAL when audio is BELOW the low threshold (quiet)
    bool goingAbove = (hystState == HYST_BELOW) && (audioLevel > AUDIO_THRESHOLD_HIGH_ADC);
    bool goingBelow = (hystState == HYST_ABOVE) && (audioLevel < AUDIO_THRESHOLD_LOW_ADC);

    if (goingAbove || goingBelow)
    {
        debounceCounter++;
        if (debounceCounter >= DEBOUNCE_COUNT)
        {
            debounceCounter = 0;
            if (goingAbove)
            {
                hystState = HYST_ABOVE;  // Entering loud zone
                alertState = ALERT_HIGH; // Sound detected
            }
            else
            {
                hystState = HYST_BELOW;  // Leaving loud zone
                alertState = ALERT_NORMAL; // Quiet
            }
        }
    }
    else
    {
        debounceCounter = 0; // No persistent transition – reset
    }

    // --- Write results back into shared struct -----------------------------
    data->audioAlertState = alertState;
    data->audioHystState = hystState;
    data->audioDebounceCounter = debounceCounter;
}
