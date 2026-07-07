/*
 * sim.c
 *
 *  Created on: May 4, 2026
 *      Author: R
 */

#include <string.h>
#include <stdint.h>
#include <stdlib.h>   //for RAND

#include <stm32f4xx_hal.h>
#include <stdio.h>
#include "sim.h"
#include "log.h"

//============================================================================
VehicleData vehicle = {
    .engine_load = 45.0f,
    .coolant_temp = 85,
    .short_term_fuel_trim = 2,
    .long_term_fuel_trim = -1,
    .engine_rpm = 1500,
    .vehicle_speed = 0,
    .intake_air_temp = 35,
    .maf_air_flow = 12.5f,
    .throttle_position = 18,
    .o2_voltage = 0.45f,
    .fuel_pressure = 350,
    .fuel_level = 75,
    .barometric_pressure = 101,
    .control_module_voltage = 13.8f,
    .ambient_air_temp = 25,
    .engine_total_hours = 3600*365*3,    // Engine running time in seconds
    .odometer_km = 5000,           // Odometer in kilometers
    .dtc_codes = {1,2,3,4},          // Stored DTC codes
    .dtc_count = 1              // Number of active DTCs

};


//=========================================================================
void Print_SIM_Screen(void) {
    // Clear terminal (optional)
    printf("\033[2J\033[H");  // ANSI escape codes to clear screen

    // Print header
    printf("========================================\r\n");
    printf("      OBD-II Simulator for STM32F4      \r\n");
    printf("      Version: 1.0.1                    \r\n");
    printf("      Copyright 4/5/2026               \r\n");
    printf("========================================\r\n\n");
}


//=========================================================================
void Print_Simulator_Status(void)
{

    // Print simulator status
    printf("Simulator Status:\r\n");
    printf("  Mode: %s\r\n", (vehicle.engine_rpm > 1000) ? "RUNNING" : "IDLE");
    //printf("  Supported PIDs: 01-20, 21-40, 41-60\r\n\n");

    // Print current simulated values
    printf("Current Values:\r\n");
    printf("  Engine RPM: %d\r\n", vehicle.engine_rpm);
    printf("  Vehicle Speed: %d km/h\r\n", vehicle.vehicle_speed);
    printf("  Coolant Temp: %d °C\r\n", vehicle.coolant_temp);
    printf("  Throttle Position: %d%%\r\n", vehicle.throttle_position);
    printf("  Fuel Level: %d%%\r\n", vehicle.fuel_level);

    printf("  Odometer: %ld km\r\n", vehicle.odometer_km);
    printf("  Time: %ld-%ld sec\r\n\n", (uint32_t)(vehicle.engine_total_hours>>32), (uint32_t)vehicle.engine_total_hours);



    // Print help footer
    printf("Commands: s=status, r=reset, d=toggle dyn, h=help\r\n");
    printf("========================================\r\n");
}

/**
  * @brief Simulate changing vehicle data
  */
void OBD2_SimulateData(void) {
    // Simple simulation - adjust values based on conditions
    static uint32_t last_update = 0;
    uint32_t now = HAL_GetTick();

    if (now - last_update < 500) { // Update every 500ms
        return;
    }
    last_update = now;

    float delta_time = (now - last_update) / 1000.0f; // Convert to seconds
    // Update engine runtime (convert milliseconds to seconds)
    vehicle.engine_total_hours += (uint64_t)(delta_time);



    // Update odometer based on speed (km/h to km/100ms)
    if (vehicle.vehicle_speed > 0) {
        float distance = (vehicle.vehicle_speed * delta_time) / 3600.0f;
        vehicle.odometer_km += (uint32_t)(distance * 1000); // Convert to meters
    }

    // Random small variations
    vehicle.throttle_position += (rand() % 3) - 1;
    if (vehicle.throttle_position > 100) vehicle.throttle_position = 100;
    if (vehicle.throttle_position < 0) vehicle.throttle_position = 0;

    // Simulate engine behavior based on throttle
    float throttle_factor = vehicle.throttle_position / 100.0f;

    // Random parameter variations
    vehicle.vehicle_speed += (uint8_t)(10 * throttle_factor);
    if(vehicle.vehicle_speed > 0)
    	vehicle.vehicle_speed -= 1;   //resistance

    // Engine RPM (idle at 800, max at 6000)
    vehicle.engine_rpm = 800 + (uint16_t)(5200 * throttle_factor);

    // Engine load roughly follows throttle
    vehicle.engine_load = 10.0f + 70.0f * throttle_factor;

    // Coolant temp stabilizes around 85-95 when running
    if (vehicle.engine_rpm > 1000) {
        if (vehicle.coolant_temp < 85) vehicle.coolant_temp++;
        else if (vehicle.coolant_temp > 95) vehicle.coolant_temp--;
    } else {
        // Cool down when idling
        if (vehicle.coolant_temp > 80) vehicle.coolant_temp--;
    }

    // Randomize fuel trims slightly
    vehicle.short_term_fuel_trim = -5 + (rand() % 10);
    vehicle.long_term_fuel_trim = -3 + (rand() % 6);

    // Simulate MAF based on RPM and throttle
    vehicle.maf_air_flow = 2.0f + (vehicle.engine_rpm / 500.0f) * throttle_factor;

    // Simulate O2 sensor voltage
    vehicle.o2_voltage = 0.1f + 0.8f * throttle_factor;



    // Random DTC generation (1% chance every minute)
    if ((now % 60000) < 100 && vehicle.dtc_count < 4) {
        if (rand() % 100 == 0) {
            // Generate random DTC (P0xxx format)
            vehicle.dtc_codes[vehicle.dtc_count++] = 0x0 << 14 + (rand() & 0x1FFF);
            PRINT_WARN("New DTC generated: P%04X", (uint16_t) vehicle.dtc_codes[vehicle.dtc_count-1]);
            //printf("New DTC generated: P%04X\r\n", (uint16_t) vehicle.dtc_codes[vehicle.dtc_count-1]);
        }
    }

}
//=========================================================================================
void OBD2_Short_Print()
{
    printf("Thr: %d, RPM= %d, Temp= %d\r\n", vehicle.throttle_position, vehicle.engine_rpm, vehicle.coolant_temp);
}


