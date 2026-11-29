#ifndef SOLARCHARGE_TELEMETRY_H
#define SOLARCHARGE_TELEMETRY_H

#include <stddef.h>
#include "charge_controller.h"

/* Writes one newline-terminated JSON telemetry record. */
int sc_format_telemetry(char *destination, size_t capacity,
                        const sc_sensor_reading_t *reading,
                        const sc_decision_t *decision);

#endif
