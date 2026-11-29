#ifndef SOLARCHARGE_CHARGE_CONTROLLER_H
#define SOLARCHARGE_CHARGE_CONTROLLER_H

#include <stdbool.h>

typedef struct {
    float solar_voltage_v;
    float battery_voltage_v;
    float receiver_voltage_v;
    bool vehicle_detected;
    bool emergency_stop;
} sc_sensor_reading_t;

typedef enum {
    SC_STATE_IDLE = 0,
    SC_STATE_WAITING_FOR_VEHICLE,
    SC_STATE_CHARGING,
    SC_STATE_LOW_SOLAR,
    SC_STATE_BATTERY_LIMIT,
    SC_STATE_FAULT
} sc_state_t;

typedef struct {
    float solar_min_v;
    float battery_min_v;
    float battery_max_v;
    float receiver_min_v;
    float receiver_max_v;
} sc_limits_t;

typedef struct {
    sc_state_t state;
    bool coil_driver_enable;
    bool fault_latched;
    const char *reason;
} sc_decision_t;

sc_limits_t sc_default_limits(void);
bool sc_reading_is_valid(const sc_sensor_reading_t *reading);
sc_decision_t sc_evaluate(const sc_sensor_reading_t *reading,
                          const sc_limits_t *limits);
const char *sc_state_name(sc_state_t state);

#endif
