#include "solarcharge/charge_controller.h"
#include "solarcharge/telemetry.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    const bool fault = argc > 1 && strcmp(argv[1], "--fault-demo") == 0;
    const sc_sensor_reading_t sample = {
        .solar_voltage_v = fault ? 18.2f : 18.2f,
        .battery_voltage_v = fault ? 15.1f : 13.1f,
        .receiver_voltage_v = 8.4f,
        .vehicle_detected = true,
        .emergency_stop = false
    };
    const sc_limits_t limits = sc_default_limits();
    const sc_decision_t decision = sc_evaluate(&sample, &limits);
    char record[256];
    const int length = sc_format_telemetry(record, sizeof(record), &sample, &decision);

    if (length < 0 || (size_t)length >= sizeof(record)) {
        fputs("Unable to format telemetry record\n", stderr);
        return 1;
    }
    fputs(record, stdout);
    return decision.state == SC_STATE_FAULT ? 2 : 0;
}
