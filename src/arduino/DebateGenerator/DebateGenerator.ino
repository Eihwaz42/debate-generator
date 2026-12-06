/*
 * Based on the original Waveshare example code.
 * Modified for the Debate Generator project in December 2026.
 * Licensed under the Apache License, Version 2.0.
 * See licenses/Apache-2.0.txt.
 */

#include "user_config.h"
#include "lvgl_port.h"
#include "esp_err.h"
#include "i2c_bsp.h"
#include "src/lcd_bl_bsp/lcd_bl_pwm_bsp.h"
#include "battery.h"

// Handle long presses on the physical power button.
static void check_power_button(void)
{
    // Preserve the button state between successive calls.
    static bool ready = false;
    static bool pressed = false;
    static unsigned long press_start = 0;

    // Wait for the button to be released after startup
    // to prevent an immediate shutdown.
    // The power button is active-low (LOW when pressed).
    if (digitalRead(EXAMPLE_PIN_NUM_SYS_OUT) == HIGH)
    {
        ready = true;
        pressed = false;
        return;
    }

    if (!ready)
        return;

    // Record the beginning of the press.
    if (!pressed)
    {
        pressed = true;
        press_start = millis();
    }

    // Turn off the device after a two-second press.
    if (millis() - press_start >= 2000)
    {
        ready = false;
        power_off();
    }
}

// Initialize hardware and application components at startup.
void setup()
{
    // Initialize the I2C communication bus.
    i2c_master_Init();

    // Initialize serial communication for debugging.
    Serial.begin(115200);

    // Configure battery voltage measurements.
    battery_init();

    // Configure the physical power button as an active-low input.
    pinMode(EXAMPLE_PIN_NUM_SYS_OUT, INPUT_PULLUP);

    // Initialize the display, touch input and LVGL interface.
    lvgl_port_init();

    // Initialize the display backlight at maximum brightness.
    lcd_bl_pwm_bsp_init(LCD_PWM_MODE_255);
}

// Monitor the power button while LVGL runs in a separate FreeRTOS task.
void loop()
{
    check_power_button();

    // Poll the button approximately every 20 milliseconds.
    delay(20);
}