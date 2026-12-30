#ifndef SSD1315_graphics_H
#define SSD1315_graphics_H

// Includes
#include "SSD1315.h"
#include <stdint.h>
#include <stdbool.h>

// Defines
#define SSD1315_BYTES_TO_PIXELS 1024 // 128 x 64 OLED Screen

// Structs
typedef struct
{
    uint8_t xStart;
    uint8_t yStart;
    uint8_t xEnd;
    uint8_t yEnd;
} Rectangle;

// Functions
void SSD1315_SetPixel(uint8_t xAxis, uint8_t yAxis, bool onOff); // x = 0 to 127, y = 0 to 63
void SSD1315_DrawLine(uint8_t xStart, uint8_t yStart, uint8_t xEnd, uint8_t yEnd);
void SSD1315_DrawRectangle(uint8_t xStart, uint8_t yStart, uint8_t xEnd, uint8_t yEnd);

void SSD1315_DrawBitmap( // Draw full images based on bitmaps
    uint8_t x, // Where to start drawing on OLED Screen
    uint8_t y, // Where to start drawing on OLED Screen
    uint8_t width, // How wide the bitmap is
    uint8_t height, // How tall the bitmap is
    const uint8_t *bitmap // Reference to the bitmap
);

uint16_t SSD1315_DrawText(uint8_t y, const char *text);

void SSD1315_FillRectangle(Rectangle *rectangle); // Fill any rectangle

void SSD1315_ClearArea(const Rectangle *rectangle);

void SSD1315_DrawTop(uint8_t batteryPercentage, bool alarmActive); // Draw everything in the top part
void SSD1315_DrawTime(const char *time);
void SSD1315_DrawBottom(const char *date); // Draw everything at the bottom part

void SSD1315_DrawYear(const char *year); // Draws year while editing it

void ClearBuffer();

// Transmits the framebuffer to the OLED
HAL_StatusTypeDef SSD1315_UpdateScreen(I2C_HandleTypeDef *hi2c);

#endif