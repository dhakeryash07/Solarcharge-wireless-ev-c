#include "solarcharge/charge_controller.h"

#include <math.h>
#include <stddef.h>

sc_limits_t sc_default_limits(void)
{
    const sc_limits_t limits = {
        .solar_min_v = 12.0f,
        .battery_min_v = 10.8f,
        .battery_max_v = 14.4f,
        .receiver_min_v = 3.0f,
        .receiver_max_v = 24.0f
    };
    return limits;
}

bool sc_reading_is_valid(const sc_sensor_reading_t *reading)
{
    if (reading == NULL) {
        return false;
    }
    return isfinite(reading->solar_voltage_v) &&
           isfinite(reading->battery_voltage_v) &&
           isfinite(reading->receiver_voltage_v) &&
           reading->solar_voltage_v >= 0.0f &&
           reading->battery_voltage_v >= 0.0f &&
           reading->receiver_voltage_v >= 0.0f &&
           reading->solar_voltage_v <= 60.0f &&
           reading->battery_voltage_v <= 60.0f &&
           reading->receiver_voltage_v <= 60.0f;
}

sc_decision_t sc_evaluate(const sc_sensor_reading_t *reading,
                          const sc_limits_t *limits)
{
    sc_decision_t result = {
        .state = SC_STATE_FAULT,
        .coil_driver_enable = false,
        .fault_latched = true,
        .reason = "Invalid sensor reading or limits"
    };

    if (!sc_reading_is_valid(reading) || limits == NULL ||
        !isfinite(limits->solar_min_v) ||
        !isfinite(limits->battery_min_v) ||
        !isfinite(limits->battery_max_v) ||
        !isfinite(limits->receiver_min_v) ||
        !isfinite(limits->receiver_max_v) ||
        limits->solar_min_v < 0.0f ||
        limits->battery_min_v < 0.0f ||
        limits->battery_max_v <= limits->battery_min_v ||
        limits->receiver_min_v < 0.0f ||
        limits->receiver_max_v <= limits->receiver_min_v) {
        return result;
    }

    if (reading->emergency_stop) {
        result.reason = "Emergency stop active";
        return result;
    }

    if (reading->battery_voltage_v > limits->battery_max_v) {
        result.reason = "Battery over-voltage";
        return result;
    }

    if (reading->receiver_voltage_v > limits->receiver_max_v) {
        result.reason = "Receiver over-voltage";
        return result;
    }

    if (reading->solar_voltage_v < limits->solar_min_v) {
        result.state = SC_STATE_LOW_SOLAR;
        result.fault_latched = false;
        result.reason = "Solar input below operating threshold";
        return result;
    }

    if (reading->battery_voltage_v < limits->battery_min_v) {
        result.state = SC_STATE_BATTERY_LIMIT;
        result.fault_latched = false;
        result.reason = "Battery below configured operating threshold";
        return result;
    }

    if (!reading->vehicle_detected) {
        result.state = SC_STATE_WAITING_FOR_VEHICLE;
        result.fault_latched = false;
        result.reason = "Waiting for receiver vehicle";
        return result;
    }

    if (reading->receiver_voltage_v < limits->receiver_min_v) {
        result.state = SC_STATE_IDLE;
        result.fault_latched = false;
        result.reason = "Receiver coupling not established";
        return result;
    }

    result.state = SC_STATE_CHARGING;
    result.coil_driver_enable = true;
    result.fault_latched = false;
    result.reason = "Operating conditions satisfied";
    return result;
}

const char *sc_state_name(sc_state_t state)
{
    switch (state) {
    case SC_STATE_IDLE: return "IDLE";
    case SC_STATE_WAITING_FOR_VEHICLE: return "WAITING_FOR_VEHICLE";
    case SC_STATE_CHARGING: return "CHARGING";
    case SC_STATE_LOW_SOLAR: return "LOW_SOLAR";
    case SC_STATE_BATTERY_LIMIT: return "BATTERY_LIMIT";
    case SC_STATE_FAULT: return "FAULT";
    default: return "UNKNOWN";
    }
}
