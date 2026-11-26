
#if 0 //ndef _CONSOLE



#include "Plotter.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>

// Include your board LCD header. Adjust path if your project places it elsewhere.
//#include <../MCU/stm32f429i_discovery_lcd.h>
#include <stm32f429i_discovery_lcd.h>

// Configurable parameters
#define PLOT_SAMPLES        200   // number of samples shown horizontally
#define PLOT_MARGIN_LEFT    10
#define PLOT_MARGIN_RIGHT   10
#define PLOT_MARGIN_TOP     20
#define PLOT_MARGIN_BOTTOM  30

// Colors (BSP defines LCD_COLOR_*). Adjust if your BSP differs.
#ifndef LCD_COLOR_BLACK
#define LCD_COLOR_BLACK 0x0000
#endif
#ifndef LCD_COLOR_WHITE
#define LCD_COLOR_WHITE 0xFFFF
#endif
#ifndef LCD_COLOR_GRAY
#define LCD_COLOR_GRAY  0x7BEF
#endif
#ifndef LCD_COLOR_GREEN
#define LCD_COLOR_GREEN 0x07E0
#endif
#ifndef LCD_COLOR_RED
#define LCD_COLOR_RED   0xF800
#endif

static int32_t y_min = 0;
static int32_t y_max = 2000; // default range (e.g., 0..2000 mA)
static int32_t samples[PLOT_SAMPLES];
static uint32_t initialized = 0;

// Plot rectangle in pixel coordinates
static uint16_t lcd_width;
static uint16_t lcd_height;
static uint16_t plot_x;
static uint16_t plot_y;
static uint16_t plot_w;
static uint16_t plot_h;

// Internal helpers
static void ensure_lcd_init(void)
{
    if (!initialized) {
        BSP_LCD_Init();
        BSP_LCD_LayerDefaultInit(0, LCD_FB_START_ADDRESS); // if using layers; safe call even if not needed
        BSP_LCD_SelectLayer(0);
        BSP_LCD_Clear(LCD_COLOR_BLACK);
        initialized = 1;
    }
}

static void compute_plot_rect(void)
{
    lcd_width = BSP_LCD_GetXSize();
    lcd_height = BSP_LCD_GetYSize();
    plot_x = PLOT_MARGIN_LEFT;
    plot_y = PLOT_MARGIN_TOP;
    plot_w = lcd_width - (PLOT_MARGIN_LEFT + PLOT_MARGIN_RIGHT);
    plot_h = lcd_height - (PLOT_MARGIN_TOP + PLOT_MARGIN_BOTTOM);
    if (plot_w < 10) plot_w = 10;
    if (plot_h < 10) plot_h = 10;
}

void Plotter_Init(void)
{
    ensure_lcd_init();
    compute_plot_rect();

    // initialize buffer to mid-range
    int32_t mid = (y_min + y_max) / 2;
    for (int i = 0; i < PLOT_SAMPLES; ++i) samples[i] = mid;

    // Clear full screen and draw axes
    BSP_LCD_Clear(LCD_COLOR_BLACK);
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_SetBackColor(LCD_COLOR_BLACK);
    BSP_LCD_SetFont(&Font12);

    // Title
    BSP_LCD_DisplayStringAt(0, 0, (uint8_t*)"Current Simulation", CENTER_MODE);

    // Draw plot area background
    BSP_LCD_SetTextColor(LCD_COLOR_GRAY);
    BSP_LCD_FillRect(plot_x, plot_y, plot_w, plot_h);

    // Draw axes (frame)
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_DrawRect(plot_x - 1, plot_y - 1, plot_w + 2, plot_h + 2);

    // Y tick labels
    char buf[16];
    snprintf(buf, sizeof(buf), "%ld", (long)y_max);
    BSP_LCD_DisplayStringAt(plot_x, plot_y - 15, (uint8_t*)buf, LEFT_MODE);
    snprintf(buf, sizeof(buf), "%ld", (long)y_min);
    BSP_LCD_DisplayStringAt(plot_x, plot_y + plot_h - 10, (uint8_t*)buf, LEFT_MODE);

    // initial draw
    Plotter_Redraw();
}

// Map a numeric sample to a Y pixel (plot coordinate system)
static uint16_t sample_to_y(int32_t s)
{
    if (y_max == y_min) return plot_y + plot_h;
    if (s < y_min) s = y_min;
    if (s > y_max) s = y_max;
    // invert y: larger values at top of plot
    int32_t dy = s - y_min;
    uint32_t ph = plot_h;
    uint16_t y = (uint16_t)(plot_y + plot_h - ((uint32_t)dy * ph / (uint32_t)(y_max - y_min)));
    return y;
}

void Plotter_SetRange(int32_t min, int32_t max)
{
    if (min >= max) return;
    y_min = min;
    y_max = max;
    // reinitialize vertical mapping and labels on next redraw
    Plotter_Redraw();
}

void Plotter_Clear(void)
{
    ensure_lcd_init();
    compute_plot_rect();
    // reset samples to mid-range
    int32_t mid = (y_min + y_max) / 2;
    for (int i = 0; i < PLOT_SAMPLES; ++i) samples[i] = mid;
    BSP_LCD_SetTextColor(LCD_COLOR_GRAY);
    BSP_LCD_FillRect(plot_x, plot_y, plot_w, plot_h);
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_DrawRect(plot_x - 1, plot_y - 1, plot_w + 2, plot_h + 2);
    Plotter_Redraw();
}

void Plotter_AddSample(int32_t sample)
{
    // shift left and append (simple and deterministic)
    memmove(&samples[0], &samples[1], sizeof(int32_t) * (PLOT_SAMPLES - 1));
    samples[PLOT_SAMPLES - 1] = sample;

    // incremental redraw: clear plot area background and redraw polyline
    ensure_lcd_init();
    compute_plot_rect();

    // fill background
    BSP_LCD_SetTextColor(LCD_COLOR_GRAY);
    BSP_LCD_FillRect(plot_x, plot_y, plot_w, plot_h);

    // optional: draw horizontal grid lines (every quarter)
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    for (int i = 1; i <= 3; ++i) {
        uint16_t gy = plot_y + (plot_h * i) / 4;
        BSP_LCD_DrawHLine(gy, plot_x, plot_w); // some BSP implementations accept (y, x, length)
    }

    // draw polyline
    BSP_LCD_SetTextColor(LCD_COLOR_GREEN);
    float xstep = (float)plot_w / (float)(PLOT_SAMPLES - 1);
    for (int i = 0; i < PLOT_SAMPLES - 1; ++i) {
        uint16_t x1 = plot_x + (uint16_t)(i * xstep + 0.5f);
        uint16_t y1 = sample_to_y(samples[i]);
        uint16_t x2 = plot_x + (uint16_t)((i + 1) * xstep + 0.5f);
        uint16_t y2 = sample_to_y(samples[i + 1]);
        BSP_LCD_DrawLine(x1, y1, x2, y2);
    }

    // draw border/axes on top
    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_DrawRect(plot_x - 1, plot_y - 1, plot_w + 2, plot_h + 2);
}

void Plotter_Redraw(void)
{
    // complete redraw similar to AddSample but uses current samples buffer
    ensure_lcd_init();
    compute_plot_rect();

    BSP_LCD_SetTextColor(LCD_COLOR_GRAY);
    BSP_LCD_FillRect(plot_x, plot_y, plot_w, plot_h);

    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    for (int i = 1; i <= 3; ++i) {
        uint16_t gy = plot_y + (plot_h * i) / 4;
        BSP_LCD_DrawHLine(gy, plot_x, plot_w);
    }

    BSP_LCD_SetTextColor(LCD_COLOR_GREEN);
    float xstep = (float)plot_w / (float)(PLOT_SAMPLES - 1);
    for (int i = 0; i < PLOT_SAMPLES - 1; ++i) {
        uint16_t x1 = plot_x + (uint16_t)(i * xstep + 0.5f);
        uint16_t y1 = sample_to_y(samples[i]);
        uint16_t x2 = plot_x + (uint16_t)((i + 1) * xstep + 0.5f);
        uint16_t y2 = sample_to_y(samples[i + 1]);
        BSP_LCD_DrawLine(x1, y1, x2, y2);
    }

    BSP_LCD_SetTextColor(LCD_COLOR_WHITE);
    BSP_LCD_DrawRect(plot_x - 1, plot_y - 1, plot_w + 2, plot_h + 2);

    // draw min/max labels
    char buf[16];
    snprintf(buf, sizeof(buf), "%ld", (long)y_max);
    BSP_LCD_DisplayStringAt(plot_x, plot_y - 15, (uint8_t*)buf, LEFT_MODE);
    snprintf(buf, sizeof(buf), "%ld", (long)y_min);
    BSP_LCD_DisplayStringAt(plot_x, plot_y + plot_h - 10, (uint8_t*)buf, LEFT_MODE);
}


#endif  //
