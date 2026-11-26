
#ifndef PLOTTER_H
#define PLOTTER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

	// Initialize the plotter and LCD drawing area.
	// Call once after BSP_LCD_Init() (Plotter_Init will call it if not already).
	void Plotter_Init(void);

	// Set the numeric range displayed on the Y axis (min <= max).
	void Plotter_SetRange(int32_t y_min, int32_t y_max);

	// Push a new sample (e.g., current in mA). The plot scrolls left and redraws.
	void Plotter_AddSample(int32_t sample);

	// Force a full redraw (typically not needed; AddSample redraws).
	void Plotter_Redraw(void);

	// Optional: clear plot area
	void Plotter_Clear(void);

#ifdef __cplusplus
}
#endif

#endif // PLOTTER_H
