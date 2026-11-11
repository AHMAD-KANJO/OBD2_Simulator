/*
 * sim.h
 *
 *  Created on: May 4, 2026
 *      Author: R
 */

#ifndef SRC_SIM_H_
#define SRC_SIM_H_

#include <stdint.h>

// Simulated vehicle data
typedef struct {
    float engine_load;          // Percentage (0-100)
    uint8_t coolant_temp;       // Degrees Celsius (-40 to 215)
    int8_t short_term_fuel_trim; // Percentage (-100 to 99.22)
    int8_t long_term_fuel_trim;  // Percentage (-100 to 99.22)
    uint16_t engine_rpm;        // RPM (0-16383.75)
    uint8_t vehicle_speed;      // km/h (0-255)
    uint8_t intake_air_temp;    // Degrees Celsius (-40 to 215)
    float maf_air_flow;         // g/s (0-655.35)
    uint8_t throttle_position;  // Percentage (0-100)
    float o2_voltage;           // Volts (0-1.275)
    uint16_t fuel_pressure;     // kPa (0-765)
    uint8_t fuel_level;         // Percentage (0-100)
    uint8_t barometric_pressure; // kPa (0-255)
    float control_module_voltage; // Volts (0-65.535)
    uint8_t ambient_air_temp;   // Degrees Celsius (-40 to 215)

    // Extended parameters
    uint64_t engine_total_sec;    // Engine running time in seconds
    uint32_t odometer_km;           // Odometer in kilometers
    uint32_t dtc_codes[4];          // Stored DTC codes
    uint8_t dtc_count;              // Number of active DTCs

    uint32_t Samples; // Number of samples
    uint32_t last_update; // Timestamp of the last update

} VehicleData;

extern VehicleData vehicle;

void Print_SIM_Screen(void);

void Print_Simulator_Status(void);

void OBD2_SimulateData(void);

void Toyota_Corolla_SendFrames();

#endif /* SRC_SIM_H_ */
