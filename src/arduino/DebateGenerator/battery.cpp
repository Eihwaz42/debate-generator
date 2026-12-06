#include "battery.h"
#include "user_config.h"
#include <Arduino.h>

// Configure ADC attenuation for battery voltage measurements.
void battery_init(void)
{
    analogSetPinAttenuation(EXAMPLE_PIN_NUM_BAT_ADC, ADC_11db);
}

// Measure the battery voltage in volts.
float battery_get_voltage(void)
{
    uint32_t total = 0;

    // Average 32 samples to reduce ADC measurement noise.
    for (int i = 0; i < 32; i++)
        total += analogReadMilliVolts(EXAMPLE_PIN_NUM_BAT_ADC);

    float average = total / 32.0f;

    // Compensate for the 3:1 voltage divider and convert mV to V.
    return average * 3.0f / 1000.0f;
}

// Estimate the battery charge level using linear voltage interpolation.
int battery_get_percentage(void)
{
    float voltage = battery_get_voltage();

    // Clamp the estimated percentage to the 0-100% range.
    if (voltage >= 4.2f)
        return 100;

    if (voltage <= 3.3f)
        return 0;

    // Approximation: LiPo discharge is not actually linear.
    return (int)((voltage - 3.3f) / (4.2f - 3.3f) * 100.0f);
}