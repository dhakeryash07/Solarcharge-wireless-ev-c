#include "solarcharge/charge_controller.h"
#include "solarcharge/telemetry.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static int failures;
#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #condition); \
    failures++; } } while (0)

static sc_sensor_reading_t nominal_reading(void)
{
    const sc_sensor_reading_t reading = {
        .solar_voltage_v = 18.0f, .battery_voltage_v = 13.0f,
        .receiver_voltage_v = 8.0f, .vehicle_detected = true,
        .emergency_stop = false
    };
    return reading;
}

int main(void)
{
    const sc_limits_t limits = sc_default_limits();
    sc_sensor_reading_t reading = nominal_reading();
    sc_decision_t decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_CHARGING);
    CHECK(decision.coil_driver_enable);

    reading.vehicle_detected = false;
    decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_WAITING_FOR_VEHICLE);
    CHECK(!decision.coil_driver_enable);

    reading = nominal_reading(); reading.solar_voltage_v = 8.0f;
    decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_LOW_SOLAR);
    CHECK(!decision.coil_driver_enable);

    reading = nominal_reading(); reading.battery_voltage_v = 15.0f;
    decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_FAULT);
    CHECK(decision.fault_latched);

    reading = nominal_reading(); reading.emergency_stop = true;
    decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_FAULT);
    CHECK(!decision.coil_driver_enable);

    reading = nominal_reading(); reading.receiver_voltage_v = 0.5f;
    decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_IDLE);
    CHECK(!decision.coil_driver_enable);

    reading = nominal_reading(); reading.solar_voltage_v = NAN;
    CHECK(!sc_reading_is_valid(&reading));
    decision = sc_evaluate(&reading, &limits);
    CHECK(decision.state == SC_STATE_FAULT);

    decision = sc_evaluate(NULL, &limits);
    CHECK(decision.state == SC_STATE_FAULT);

    reading = nominal_reading();
    char json[256];
    const int written = sc_format_telemetry(json, sizeof(json), &reading,
        &(sc_decision_t){SC_STATE_CHARGING, true, false, "Operating conditions satisfied"});
    CHECK(written > 0);
    CHECK(strstr(json, "\"coil_enable\":true") != NULL);

    if (failures != 0) {
        fprintf(stderr, "%d test(s) failed\n", failures);
        return 1;
    }
    puts("All 9 C tests passed.");
    return 0;
}
