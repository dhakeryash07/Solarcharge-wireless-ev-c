#include "solarcharge/telemetry.h"
#include <stdio.h>

int sc_format_telemetry(char *destination, size_t capacity,
                        const sc_sensor_reading_t *reading,
                        const sc_decision_t *decision)
{
    if (destination == NULL || capacity == 0U || reading == NULL || decision == NULL) {
        return -1;
    }
    return snprintf(destination, capacity,
        "{\"solar_v\":%.2f,\"battery_v\":%.2f,\"receiver_v\":%.2f,"
        "\"vehicle_detected\":%s,\"coil_enable\":%s,\"state\":\"%s\",\"reason\":\"%s\"}\n",
        (double)reading->solar_voltage_v,
        (double)reading->battery_voltage_v,
        (double)reading->receiver_voltage_v,
        reading->vehicle_detected ? "true" : "false",
        decision->coil_driver_enable ? "true" : "false",
        sc_state_name(decision->state), decision->reason);
}
