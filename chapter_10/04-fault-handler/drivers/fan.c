#include "fan.h"

#include "pwm.h"
#include "gpio.h"

/*
 * Channel 3 of PWM_2 comes out on PB10. The pin drives the fan through a
 * logic-level N-channel MOSFET, never directly. 20 kHz keeps the
 * switching above the range most people can hear.
 */
#define FAN_PWM PWM_2
#define FAN_PWM_CHANNEL PWM_CHANNEL_3
#define FAN_PWM_HZ 20000u
#define FAN_PIN_PORT GPIO_B
#define FAN_PIN 10u

void fan_init(void)
{
    const pwm_config_t config = { .frequency_hz = FAN_PWM_HZ };

    pwm_init(FAN_PWM, &config);
    pwm_enable_channel(FAN_PWM, FAN_PWM_CHANNEL);
}

void fan_set_speed(uint8_t percent)
{
    pwm_set_duty(FAN_PWM, FAN_PWM_CHANNEL, percent);
}

/*
 * Turns the fan off without trusting anything in RAM: the pin leaves the
 * timer and becomes a plain output driven low. It is meant for the fault
 * path, where the state of the PWM driver may have been corrupted.
 */
void fan_force_off(void)
{
    static const gpio_config_t output =
    {
        .direction = GPIO_DIRECTION_OUTPUT,
        .output_type = GPIO_PUSH_PULL,
        .pull = GPIO_PULL_NONE
    };

    gpio_write_pin(FAN_PIN_PORT, FAN_PIN, false);
    gpio_configure(FAN_PIN_PORT, FAN_PIN, &output);
}
