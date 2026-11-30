#include "led.h"
#include "bme280.h"
#include "log.h"
#include "report.h"
#include "button.h"
#include "console.h"
#include "event_queue.h"
#include "system_timer.h"
#include "soft_timer.h"
#include "soil_moisture.h"
#include "fan.h"
#include "power_manager.h"
#include "fsm.h"
#include "limits.h"
#include "stack_monitor.h"
#include "watchdog.h"
#include "recovery.h"
#include "fault.h"
#include <stdio.h>

#define BME280_I2C_ADDR 0x76
#define SMOKE_TICK_GUARD  100000u
#define SMOKE_PROBE_MAX   4095u
#define RECOVERY_LIMIT    3u
#define SENSOR_FAILURE_LIMIT 3u
#define IMPLAUSIBLE_TEST_C   213.0f

static bme280_t sensor;

static const bme280_config_t sensor_config =
{
    .temperature_oversampling = BME280_OVERSAMPLING_X1,
    .pressure_oversampling = BME280_OVERSAMPLING_X1,
    .humidity_oversampling = BME280_OVERSAMPLING_X1,
    .mode = BME280_MODE_FORCED,
    .filter = BME280_FILTER_OFF
};

static soft_timer_t report_timer = { .interval_ms = 1000u };
static soft_timer_t stable_timer = { .interval_ms = 60000u };

static volatile uint32_t events_dropped;
static uint32_t sensor_failures;
static bool sensor_lost;
static bool inject_implausible;

static volatile uint16_t last_probe_sample;
static volatile bool probe_sample_seen;

/*
 * Both readings end here: the probe sample from the queue and the
 * temperature from the loop. The machine receives one combined input.
 */
static void dispatch_limits(void)
{
    if (sensor_lost || limits_temperature_high() ||
        limits_probe_high())
    {
        fsm_dispatch(INPUT_OVER_THRESHOLD, 0u);
    }
    else
    {
        fsm_dispatch(INPUT_WITHIN_LIMITS, 0u);
    }
}

static void smoke_report(const char *name, bool passed)
{
    char message[32];

    snprintf(message, sizeof(message), "smoke %s: %s", name,
             passed ? "PASS" : "FAIL");

    log_info(message);
}

static bool smoke_test_sensor(void)
{
    bme280_reading_t reading;

    return bme280_read(&sensor, &reading) == BME280_OK;
}

static bool smoke_test_probe(void)
{
    return probe_sample_seen && (last_probe_sample <= SMOKE_PROBE_MAX);
}

static bool smoke_test_tick(void)
{
    uint32_t start = system_timer_get_ms();
    uint32_t guard = 0u;

    while ((system_timer_get_ms() == start) && (guard < SMOKE_TICK_GUARD))
    {
        guard++;
    }

    return system_timer_get_ms() != start;
}

static bool smoke_test_queue(void)
{
    event_queue_t queue = { 0 };
    const event_t sent = { .type = EVENT_UART_RX, .data = 0x5Au };
    event_t received;

    if (!event_queue_put(&queue, sent))
    {
        return false;
    }

    if (!event_queue_get(&queue, &received))
    {
        return false;
    }

    return (received.type == sent.type) && (received.data == sent.data);
}

static void smoke_run_all(void)
{
    log_info("smoke: start");
    smoke_report("sensor", smoke_test_sensor());
    smoke_report("probe", smoke_test_probe());
    smoke_report("tick", smoke_test_tick());
    smoke_report("queue", smoke_test_queue());
    log_info("smoke: done");
}

static void hang_test(void)
{
    log_warning("test: main loop stopped");
    led_set(true);

    while (1)
    {
    }
}

static void fault_test(void)
{
    void (*code_in_text)(void) = (void (*)(void))0x31303033u;

    log_warning("test: calling an invalid address");
    code_in_text();
}

void fault_safe_state(void)
{
    fan_force_off();
}

static void handle_command(uint8_t command)
{
    if (command == 's')
    {
        fsm_dispatch(INPUT_START, 0u);
    }
    else if (command == 'e')
    {
        fsm_dispatch(INPUT_STOP, 0u);
    }
    else if ((command >= '0') && (command <= '9'))
    {
        fsm_dispatch(INPUT_FAN_SPEED, (command - '0') * 10u);
    }
    else if (command == 'm')
    {
        report_stack_unused(stack_monitor_unused_bytes());
    }
    else if (command == 'x')
    {
        stack_monitor_force_overflow();
    }
    else if (command == 't')
    {
        smoke_run_all();
    }
    else if (command == 'w')
    {
        hang_test();
    }
    else if (command == 'f')
    {
        fault_test();
    }
    else if (command == 'v')
    {
        inject_implausible = true;
    }
}

static void handle_probe_sample(uint16_t sample)
{
    if (fsm_state() != STATE_IDLE)
    {
        report_soil_moisture(sample);
        limits_check_probe(sample);
        dispatch_limits();
    }
}

/* handle_event() no longer decides anything: it translates events
 * into the inputs of the state machine. */
static void handle_event(event_t event)
{
    if (event.type == EVENT_BUTTON_PRESSED)
    {
        fsm_dispatch(INPUT_BUTTON, 0u);
    }
    else if (event.type == EVENT_UART_RX)
    {
        handle_command((uint8_t)event.data);
    }
    else if (event.type == EVENT_SOIL_SAMPLE_READY)
    {
        handle_probe_sample((uint16_t)event.data);
    }
}

static void try_sensor_recovery(void)
{
    if ((bme280_recover(&sensor) == BME280_OK) &&
        (bme280_configure(&sensor, &sensor_config) == BME280_OK))
    {
        log_info("sensor: bus recovered");
    }
}

static void on_sensor_failure(void)
{
    sensor_failures++;

    if (sensor_failures == 1u)
    {
        log_warning("sensor: read failed");
    }

    if (sensor_failures == SENSOR_FAILURE_LIMIT)
    {
        sensor_lost = true;
        log_error("sensor: lost");
    }

    if (sensor_lost)
    {
        dispatch_limits();
        try_sensor_recovery();
    }
}

static void on_sensor_success(void)
{
    if (sensor_lost)
    {
        log_info("sensor: back");
    }

    sensor_failures = 0u;
    sensor_lost = false;
}

static void read_temperature(void)
{
    bme280_reading_t reading;

    log_debug("sensor: read start");

    if (bme280_read(&sensor, &reading) != BME280_OK)
    {
        on_sensor_failure();
        return;
    }

    if (inject_implausible)
    {
        reading.temperature = IMPLAUSIBLE_TEST_C;
        inject_implausible = false;
    }

    if (!limits_temperature_plausible(reading.temperature))
    {
        log_warning("sensor: implausible reading rejected");
        on_sensor_failure();
        return;
    }

    log_debug("sensor: read ok");
    on_sensor_success();
    report_temperature(reading.temperature);
    limits_check_temperature(reading.temperature);
    dispatch_limits();
}

static void check_dropped_events(void)
{
    static uint32_t reported;
    uint32_t dropped = events_dropped;

    if (dropped != reported)
    {
        report_events_dropped(dropped);
        reported = dropped;
    }
}

/*
 * Callbacks registered with the drivers. They run inside the drivers'
 * interrupt handlers, at preemption priority 5, so they only publish an
 * event and return. The drivers no longer know about the queue.
 */
static void publish(event_t event)
{
    if (!event_queue_put(&app_events, event))
    {
        events_dropped++;
    }
}

static void on_button_press(void)
{
    const event_t event = { .type = EVENT_BUTTON_PRESSED };

    publish(event);
}

static void on_console_byte(uint8_t byte)
{
    const event_t event = { .type = EVENT_UART_RX, .data = byte };

    publish(event);
}

static void on_probe_sample(uint16_t sample)
{
    last_probe_sample = sample;
    probe_sample_seen = true;

    const event_t event =
    {
        .type = EVENT_SOIL_SAMPLE_READY,
        .data = sample
    };

    publish(event);
}

/* The LED is an output of the state: off in IDLE, a one-second period
 * in MONITOR, a 250 ms period in ALERT. */
static void update_led(uint32_t now)
{
    fsm_state_t current = fsm_state();

    if (current == STATE_MONITOR)
    {
        led_set((now % 1000u) < 500u);
    }
    else if (current == STATE_ALERT)
    {
        led_set((now % 250u) < 125u);
    }
    else
    {
        led_set(false);
    }
}

static void resume_after_reset(void)
{
    if (!recovery_after_failure())
    {
        return;
    }

    if (recovery_failure_count() >= RECOVERY_LIMIT)
    {
        log_error("recovery: too many resets, staying idle");
        return;
    }

    if (recovery_was_active())
    {
        fsm_dispatch(INPUT_START, 0u);
    }
}

int main(void)
{
    stack_monitor_init();
    led_init();
    log_init();
    recovery_init();
    report_reset(recovery_cause_name(), recovery_failure_count());

    recovery_fault_t last_fault;

    if (recovery_last_fault(&last_fault))
    {
        report_fault(&last_fault);
    }

    if (!watchdog_start())
    {
        log_error("watchdog: not started");
    }

    system_timer_init();
    button_init();
    button_set_press_callback(on_button_press);
    button_enable_interrupt();
    console_set_rx_callback(on_console_byte);
    console_init();
    soil_moisture_set_sample_callback(on_probe_sample);
    soil_moisture_init();
    fan_init();
    power_manager_init();

    if ((bme280_init(&sensor, BME280_I2C_ADDR) != BME280_OK) ||
        (bme280_configure(&sensor, &sensor_config) != BME280_OK))
    {
        log_error("sensor: not found, starting without it");
        sensor_failures = SENSOR_FAILURE_LIMIT;
        sensor_lost = true;
    }

    log_info("ready: s start, e stop, 0-9 fan in alert, button stop");
    log_info("tests: m stack, x overflow, t smoke, w hang, f fault, "
             "v bad value");

    soft_timer_start(&report_timer, system_timer_get_ms());
    soft_timer_start(&stable_timer, system_timer_get_ms());
    resume_after_reset();

    while (1)
    {
        event_t event;
        uint32_t now = system_timer_get_ms();

        while (event_queue_get(&app_events, &event))
        {
            handle_event(event);
        }

        check_dropped_events();

        if (soft_timer_expired(&report_timer, now) &&
            (fsm_state() != STATE_IDLE))
        {
            read_temperature();
        }

        if (!stack_monitor_is_intact())
        {
            fault_stop(FAULT_STACK, 0u, 0u, 0u);
        }

        if (soft_timer_expired(&stable_timer, now))
        {
            recovery_mark_stable();
        }

        recovery_note_active(fsm_state() != STATE_IDLE);
        update_led(now);
        watchdog_feed();
        power_manager_sleep();
    }
}
