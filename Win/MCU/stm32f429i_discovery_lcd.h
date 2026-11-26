#ifndef stm32f429i_discovery_lcd_h
#define stm32f429i_discovery_lcd_h

#define LEFT_MODE 0
#define CENTER_MODE 1
#define RIGHT_MODE 2
#define LCD_FB_START_ADDRESS 100


extern void BSP_LCD_Init(void);
extern void BSP_LCD_LayerDefaultInit(uint16_t LayerIndex, uint32_t FB_Address);
extern void BSP_LCD_SelectLayer(uint16_t LayerIndex);
extern void BSP_LCD_Clear(uint32_t Color);
extern void BSP_LCD_SetTextColor(uint32_t Color);
extern void BSP_LCD_SetBackColor(uint32_t Color);
extern void BSP_LCD_SetFont(void* Font);
extern void BSP_LCD_DisplayStringAt(uint16_t Xpos, uint16_t Ypos, uint8_t* Text, uint8_t Mode);
extern void BSP_LCD_DrawRect(uint16_t Xpos, uint16_t Ypos, uint16_t Width, uint16_t Height);
extern void BSP_LCD_DrawHLine(uint16_t Xpos, uint16_t Ypos, uint16_t Length);
extern void BSP_LCD_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
extern uint16_t BSP_LCD_GetXSize(void);
extern uint16_t BSP_LCD_GetYSize(void);
extern void BSP_LCD_FillRect(uint16_t Xpos, uint16_t Ypos, uint16_t Width, uint16_t Height);


extern int Font12; // Placeholder for font structure, replace with actual font if available
#endif // !stm32f429i_discovery_lcd_h
