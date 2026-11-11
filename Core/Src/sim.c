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
#include "TxList.h"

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
    .engine_total_sec = 3600*365*3,    // Engine running time in seconds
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
    printf("      Copyright 4/5/2026                \r\n");
    printf("========================================\r\n\n");
}

void Print_Buffer(void* Buf, int Len)
{
    printf("  \t");

    uint8_t* p = (uint8_t*)Buf;
    for (int i = 0; i < Len; i++) {
        printf("%02X ", p[i]);
        //if ((i + 1) % 16 == 0) printf("\r\n");
    }
	//if (Len % 16 != 0) printf("\r\n");
    printf("\r\n");
}


//=========================================================================
void Print_Simulator_Status(void)
{

    // Print simulator status
    printf("Simulator Status:\r\n");
    printf("  Mode:\t\t\t%s\r\n", (vehicle.engine_rpm > 1000) ? "RUNNING" : "IDLE");
    //printf("  Supported PIDs: 01-20, 21-40, 41-60\r\n\n");

    // Print current simulated values
    printf("Current Values:\r\n");
    printf("  Engine RPM:\t\t%d\t", vehicle.engine_rpm); Print_Buffer(&vehicle.engine_rpm, sizeof(vehicle.engine_rpm));
	printf("  Vehicle Speed:\t%d km/h", vehicle.vehicle_speed); Print_Buffer(&vehicle.vehicle_speed, sizeof(vehicle.vehicle_speed));
	printf("  Coolant Temp:\t\t%d °C", vehicle.coolant_temp); Print_Buffer(&vehicle.coolant_temp, sizeof(vehicle.coolant_temp));
	printf("  Throttle Position:\t%d%%\t", vehicle.throttle_position); Print_Buffer(&vehicle.throttle_position, sizeof(vehicle.throttle_position));
	printf("  Fuel Level:\t\t%d%%\t", vehicle.fuel_level); Print_Buffer(&vehicle.fuel_level, sizeof(vehicle.fuel_level));

	printf("  Odometer:\t\t%ld km", vehicle.odometer_km); Print_Buffer(&vehicle.odometer_km, sizeof(vehicle.odometer_km));
    printf("  Engine Time:\t\t%ld-%ld sec", (uint32_t)(vehicle.engine_total_sec>>32), (uint32_t)vehicle.engine_total_sec); 
	Print_Buffer(&vehicle.engine_total_sec, sizeof(vehicle.engine_total_sec));



    // Print help footer
    printf("\nCommands: s=status, r=reset, d=toggle dyn, h=help\r\n");
    printf("========================================\r\n");
}

/**
  * @brief Simulate changing vehicle data
  */
void OBD2_SimulateData(void) {
    // Simple simulation - adjust values based on conditions
    //static uint32_t last_update = 0;
    uint32_t now = HAL_GetTick();

    if (now - vehicle.last_update < 500) { // Update every 500ms
        return;
    }
    vehicle.Samples++;
    vehicle.last_update = now;

    float delta_time = (now - vehicle.last_update) / 1000.0f; // Convert to seconds
    // Update engine runtime (convert milliseconds to seconds)
    vehicle.engine_total_sec += (uint64_t)(delta_time);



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
            vehicle.dtc_codes[vehicle.dtc_count++] = (0x0 << 14) + (rand() & 0x1FFF);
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

void Toyota_Push_Frame(uint32_t pid, uint8_t len)
{
	uint8_t data[8] = {0};
	static uint32_t Counter = 0;  // Default length for CAN frame
	// Prepare the data frame based on the PID
	switch (pid) {
	case 0x611: // Odometer
		data[0] = 0x21;
		data[2] = 0x40;
		data[3] = 0x10;
		data[4] = (vehicle.odometer_km >> 24) & 0xFF;
		data[5] = (vehicle.odometer_km >> 16) & 0xFF;
		data[6] = (vehicle.odometer_km >> 8) & 0xFF;
		data[7] = vehicle.odometer_km & 0xFF;
		break;

	case 0x0BA: // Example PID for another parameter
		data[0] = vehicle.engine_rpm >> 8;
		data[1] = vehicle.engine_rpm & 0xFF;
		break;

	case 0x622: // Example PID for another parameter
		data[0] = vehicle.vehicle_speed;
		break;

	case 0x440: // Example PID for another parameter
		data[0] = vehicle.coolant_temp + 40; // Adjusted for OBD-II format
		break;

	case 0x3A0: // Example PID for another parameter
		data[0] = (uint8_t) (vehicle.throttle_position * 255 / 100);
		break;

	default:
		data[0] = (pid >> 8) & 0xFF;
		data[1] = pid & 0xFF;
		data[4] = (Counter >> 24) & 0xFF;
		data[5] = (Counter >> 16) & 0xFF;
		data[6] = (Counter >> 8) & 0xFF;
		data[7] = Counter & 0xFF;
		Counter++; // Default to zero if unknown PID
		break;
	}

	TTxPacketList_Add( pid, data, len);
}



//=========================================================================================
void Toyota_Corolla_SendFrames()
{
	// Example: Send Odometer frame (PID 0x611)  == CAN-Rx[8]: 0x611, Data=21 00 40 10 00 08 59 5B
	//uint8_t _data[8] = {0x021, 0x00, 0x40, 0x10, 0x00, 0x00, 0x00, 0x00}; // Example data

	uint32_t now = HAL_GetTick();

	if (now % 1000 == 0)  //send every 1 second
	{
		Toyota_Push_Frame( 0x611,  8);   //Odometer frame on PID = 0x611
		Toyota_Push_Frame( 0x0BA,  4);
		Toyota_Push_Frame( 0x622,  8);
		Toyota_Push_Frame( 0x440,  8);
		Toyota_Push_Frame( 0x3A0,  8);
	}

	if (now % 200 == 50)  //send every 200 ms
	{
		//Send 200 ms frames
		Toyota_Push_Frame( 0x0B4,  8);   //
		Toyota_Push_Frame( 0x0B2,  6);   //
		Toyota_Push_Frame( 0x223,  8);   //
		Toyota_Push_Frame( 0x224,  8);   //
		Toyota_Push_Frame( 0x260,  8);   //
		Toyota_Push_Frame( 0x0B0,  6);   //
		Toyota_Push_Frame( 0x232,  8);   //
		Toyota_Push_Frame( 0x2C6,  8);   //
		Toyota_Push_Frame( 0x0B4,  8);   //
		Toyota_Push_Frame( 0x2D5,  2);   //
		Toyota_Push_Frame( 0x2C4,  8);   //
	}
}


