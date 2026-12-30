/*
SSD1315 I2C Driver

Author: Adrian Liøkel
Created: November 2026
*/

#ifndef SSD1315_H
#define SSD1315_H

#include "stm32h7xx_hal.h"      // Needed for I2C
#include "stm32h7xx_hal_i2c.h"
#include <sys/types.h>
// #include "stm32h7xx_hal_def.h"
// #include "stm32h7xx_hal_i2c.h"

// Defines. Suffix with 'p' = parameter
#define SSD1315_I2C_ADDR (0x3C << 1) // 0x3C for low || 0x3D for high. (p. 16)

#define SSD1315_CHUNK_SIZE 64 // Using 64 bytes because of dividing and transmission amount 

#define SSD1315_DISPLAY_ON 0xAF // Display ON in normal mode (p. 38)
#define SSD1315_DISPLAY_OFF 0xAE // Display OFF in normal mode (p. 38)

#define SSD1315_SET_CHARGE_PUMP 0x8D // Charge Pump Command (p. 40)
#define SSD1315p_SET_CHARGE_PUMP_MIN 0x14 // Enable Charge Pump 7.5V (p. 40)

#define SSD1315_MULTIPLEX_RATIO 0xA8 // Multiplex Ratio Command (p. 38)
#define SSD1315p_MULTIPLEX_64 0x3F // 64 Multiplexed Rows (p. 38)

#define SSD1315_SET_DISPLAY_OFFSET 0xD3 // Display Offset Command (p. 39)
#define SSD1315p_DISPLAY_OFFSET_VALUE 0x00 // Offset default value (p. 39)

#define SSD1315_SET_DISPLAY_CLOCK 0xD5 // Display Clock Command (p. 39)
#define SSD1315p_DISPLAY_CLOCK_DEFAULT 0x80 // Default Clock Configuration (p. 39)

#define SSD1315_SET_STARTING_LINE 0x40 // Default Starting Line for Display (p. 37)

#define SSD1315_SET_SEGMENT_REMAP 0xA0 // Default Segment Remapping (p. 38)

#define SSD1315_COM_SCAN_DIRECTION 0xC0 // Default COM Scan Direction (p. 39)

#define SSD1315_SET_COM_PIN_CONFIG 0xDA // COM pin configuration (p. 39)
#define SSD1315p_SET_COM_PIN_HARDWARE 0x12 // Alternative COM pin configuration, with COM Left/Right remapping disabled

#define SSD1315_SET_CONTRAST 0x81 // Set contrast command (p. 38)
#define SSD1315p_CONTRAST_RESET 0x7F // Default Contrast (p.38)

#define SSD1315_Set_PRE_CHARGE_PERIOD 0xD9 // Set Pre-charge command (p. 39)
#define SSD1315p_PRE_CHARGE_RESET 0x22 // Default pre-charge period (p. 39)

#define SSD1315_VCOMH_SELECT 0xDB // Set VCOMH Level (p. 39)
#define SSD1315p_VCOMH_LEVEL 0x20 // VCOMH De Select Level Reset (p. 39)

#define SSD1315_SET_MEMORY_ADDRESSING_MODE 0x20 // Command for setting Memory Adressing Mode (p. 37)
#define SSD1315p_HORIZONTAL_ADDRESSING_MODE 0x00 // Horizontal mode (p. 37)

#define SSD1315_SET_COLUMN_ADDRESS 0x21 // Command for Column Address (p. 37)
#define SSD1315p_COLUMN_START_ADDRESS 0x00 // Start Address default (p. 37)
#define SSD1315p_COLUMN_END_ADDRESS 0x7F // End Address default (p. 37)

#define SSD1315_SET_PAGE_ADDRESS 0x22 // Command for Page Address (p. 37)
#define SSD1315p_PAGE_START_ADDRESS 0x00 // Start Page default (p. 37)
#define SSD1315p_PAGE_END_ADDRESS 0x07 // End Page default (p. 37)

// Functions
HAL_StatusTypeDef SSD1315_SendCommand(I2C_HandleTypeDef *hi2c, uint8_t command);
HAL_StatusTypeDef SSD1315_SendCommandWithParameter(I2C_HandleTypeDef *hi2c, uint8_t command, uint8_t parameter);
HAL_StatusTypeDef SSD1315_SendCommandWithParameters(I2C_HandleTypeDef *hi2c, uint8_t parameterAmount, uint8_t command, uint8_t *parameters);

HAL_StatusTypeDef SSD1315_SendData(I2C_HandleTypeDef *hi2c, uint8_t *data, uint16_t bytes); // Send bytes to display
HAL_StatusTypeDef SSD1315_ClearDisplay(I2C_HandleTypeDef *hi2c); // Clear the display

HAL_StatusTypeDef SSD1315_DisplayON(I2C_HandleTypeDef *hi2c); // Turn on display function
HAL_StatusTypeDef SSD1315_DisplayOFF(I2C_HandleTypeDef *hi2c); // Turn off display function

HAL_StatusTypeDef SSD1315_ConfigChargePump(I2C_HandleTypeDef *hi2c); // Configure internal Charge Pump

HAL_StatusTypeDef SSD1315_ConfigDisplayClock(I2C_HandleTypeDef *hi2c); // Config Display Clock

HAL_StatusTypeDef SSD1315_ConfigMUX(I2C_HandleTypeDef *hi2c); // Config Multiplex Ratio

HAL_StatusTypeDef SSD1315_SetDisplayOffset(I2C_HandleTypeDef *hi2c); // Set Display Offset

HAL_StatusTypeDef SSD1315_SetStartLine(I2C_HandleTypeDef *hi2c); // Set starting line

HAL_StatusTypeDef SSD1315_SetSegmentRemap(I2C_HandleTypeDef *hi2c); // Set Segment Remapping

HAL_StatusTypeDef SSD1315_COMScanDirection(I2C_HandleTypeDef *hi2c); // Set COM Scan Direction

HAL_StatusTypeDef SSD1315_SetCOMPinConfig(I2C_HandleTypeDef *hi2c); // Set COM pin config

HAL_StatusTypeDef SSD1315_SetContrastConfig(I2C_HandleTypeDef *hi2c); // Set Contrast config

HAL_StatusTypeDef SSD1315_SetPreChargePeriod(I2C_HandleTypeDef *hi2c); // Set Pre-charge period

HAL_StatusTypeDef SSD1315_VCOMHSelect(I2C_HandleTypeDef *hi2c); // Select VCOMH

HAL_StatusTypeDef SSD1315_SetMemoryAddressingMode(I2C_HandleTypeDef *hi2c); // Memory Adressing Mode
HAL_StatusTypeDef SSD1315_SetAddressRange(I2C_HandleTypeDef *hi2c); // Set Column and Page range

HAL_StatusTypeDef SSD1315_Init(I2C_HandleTypeDef *hi2c); // Initialization function

#endif