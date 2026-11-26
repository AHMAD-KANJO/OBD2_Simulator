
#include <stdint.h>
#include <stdio.h>

#include "obd2.h"


TOBD2 OBD2 = { 0 };



//#include "hal_tick.h"
//#include <stdio.h>
#include <windows.h>
#include <stdint.h>

#include "log.h"
#include "stm32f4xx_hal.h"

// Global tick variable
static volatile uint32_t uwTick = 0;
static uint64_t tickStartTime = 0;
static LARGE_INTEGER frequency = { 0 };
static double ticksPerMicrosecond = 0.0;

//I included this def here because of conflict with windows definitions when #include <stm32f4xx_hal.h> 
//typedef enum
//{
//    HAL_OK = 0x00U,
//    HAL_ERROR = 0x01U,
//    HAL_BUSY = 0x02U,
//    HAL_TIMEOUT = 0x03U
//} HAL_StatusTypeDef;


/**
  * @brief Initialize the tick counter
  * @retval None
  */
HAL_StatusTypeDef HAL_InitTick(void)
{
    if (frequency.QuadPart > 0)
    {
        return -1; // Already initialized
    }

    // Get high-resolution performance counter frequency
    QueryPerformanceFrequency(&frequency);

    if (frequency.QuadPart > 0)
    {
        ticksPerMicrosecond = (double)frequency.QuadPart / 1000000.0;
    }
    else
    {
        // Fallback to low-resolution timer
        ticksPerMicrosecond = 0.001; // Approximate for GetTickCount
    }

    // Initialize start time
    LARGE_INTEGER startTime;
    QueryPerformanceCounter(&startTime);
    tickStartTime = startTime.QuadPart;

    uwTick = 0;
    PRINT_INFO("Win Tick initialized - Frequency: %llu MHz", frequency.QuadPart / 1000000l);
}

/**
  * @brief Increment the tick counter (called by timer interrupt in real HW)
  * @retval None
  */
void HAL_IncTick(void)
{
    uwTick++;
}

/**
  * @brief Get the current tick value (milliseconds)
  * @retval Current tick value
  */
uint32_t HAL_GetTick(void)
{
    if (frequency.QuadPart > 0)
    {
        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);

        // Calculate milliseconds since start
        uint64_t elapsedMicroseconds = (uint64_t)((currentTime.QuadPart - tickStartTime) / ticksPerMicrosecond);
        return (uint32_t)(elapsedMicroseconds / 1000);
    }
    else
    {
        // Fallback to Windows GetTickCount
        return GetTickCount();
    }
}

/**
  * @brief Get the tick frequency
  * @retval Tick frequency (always 1000Hz = 1ms per tick)
  */
uint32_t HAL_GetTickFreq(void)
{
    return 1000; // 1kHz = 1ms resolution
}

/**
  * @brief Delay for specified milliseconds
  * @param Delay: milliseconds to delay
  * @retval None
  */
void HAL_Delay(uint32_t Delay)
{
    if (Delay == 0) return;

    uint32_t startTick = HAL_GetTick();
    uint32_t currentTick;

    do {
        currentTick = HAL_GetTick();

        // Handle tick overflow (every ~49.7 days)
        if (currentTick < startTick) {
            break;
        }
    } while ((currentTick - startTick) < Delay);
}



/**
  * @brief Get current time in microseconds using high-performance counter
  * @retval Microseconds since initialization
  */
uint64_t HAL_GetMicroseconds(void)
{
    if (frequency.QuadPart > 0)
    {
        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);
        return (uint64_t)((currentTime.QuadPart - tickStartTime) / ticksPerMicrosecond);
    }
    else
    {
        // Fallback to millisecond precision
        return (uint64_t)HAL_GetTick() * 1000;
    }
}
/**
  * @brief Get current time in microseconds (high resolution)
  * @retval Microseconds since initialization
  */
uint64_t HAL_GetTickUS(void)
{
    return HAL_GetMicroseconds();
}
/**
  * @brief High-resolution delay in microseconds
  * @param microseconds: microseconds to delay
  * @retval None
  */
void HAL_DelayUS(uint64_t microseconds)
{
    if (microseconds == 0) return;

    uint64_t startTime = HAL_GetMicroseconds();
    uint64_t currentTime;

    do {
        currentTime = HAL_GetMicroseconds();

        // Handle overflow
        if (currentTime < startTime) {
            break;
        }
    } while ((currentTime - startTime) < microseconds);
}

//====================================== =
// This function is not needed in this simulation as we use a fixed frequency
//Freq = 1000000 in windows will give x10 faster tick increments, so we can use that for testing faster time progression
//set Freq = 0 to reset to HW frequency
void Win_HAL_SetTickFreq(uint32_t Freq)
{
    if (Freq == 0)
    {
        PRINT_INFO("Reset Freq to HW");
        frequency.QuadPart = 0;
        HAL_InitTick();
        return;
    }

    PRINT_INFO("1 us = %f", ticksPerMicrosecond);
    ticksPerMicrosecond = Freq / 1000000.0;
    PRINT_INFO("Set Freq =%u KHz, 1 us = %f Tick", Freq / 1000, ticksPerMicrosecond);
}

double HAL_GetTicksPerMicrosecond(void)
{
    return ticksPerMicrosecond;
}
