#include "led.h"
#include "button.h"
#include "bme280.h"
#include "log.h"
#include "report_temperature.h"
#include "delay.h"

#define BME280_I2C_ADDR 0x76

static bme280_t sensor;

static const bme280_config_t sensor_config =
{
    .temperature_oversampling = BME280_OVERSAMPLING_X1,
    .pressure_oversampling = BME280_OVERSAMPLING_X1,
    .humidity_oversampling = BME280_OVERSAMPLING_X1,
    .mode = BME280_MODE_FORCED,
    .filter = BME280_FILTER_OFF
};

int main(void)
{
    led_init();
    log_init();
    button_init();

    if (bme280_init(&sensor, BME280_I2C_ADDR) != BME280_OK)
    {
        log_print(LOG_ERROR, "sensor not found");
        led_set(true);

        while (1)
        {
        }
    }

    log_print(LOG_INFO, "sensor initialized");

    if (bme280_configure(&sensor, &sensor_config) != BME280_OK)
    {
        log_print(LOG_ERROR, "sensor configuration failed");
        led_set(true);

        while (1)
        {
        }
    }

    bool previous = false;

    while (1)
    {
        bool current = button_is_pressed();

        if (current && !previous)
        {
            led_toggle();
        }

        previous = current;

        bme280_reading_t reading;

        if (bme280_read(&sensor, &reading) == BME280_OK)
        {
            report_temperature(reading.temperature);
        }
        else
        {
            log_print(LOG_ERROR, "reading failed");
        }

        delay_seconds();
    }
}
