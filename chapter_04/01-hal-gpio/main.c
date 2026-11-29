#include "gpio.h"

#define LED_PORT GPIO_A
#define LED_PIN 5

#define BUTTON_PORT GPIO_C
#define BUTTON_PIN 13

int main(void)
{
    const gpio_config_t led_config =
    {
        .direction = GPIO_DIRECTION_OUTPUT,
        .output_type = GPIO_PUSH_PULL
    };

    const gpio_config_t button_config =
    {
        .direction = GPIO_DIRECTION_INPUT,
        .pull = GPIO_PULL_UP
    };

    gpio_configure(LED_PORT, LED_PIN, &led_config);
    gpio_configure(BUTTON_PORT, BUTTON_PIN, &button_config);

    while (1)
    {
        bool pressed = !gpio_read_pin(BUTTON_PORT, BUTTON_PIN);

        gpio_write_pin(LED_PORT, LED_PIN, pressed);
    }
}
