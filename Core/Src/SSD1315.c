#include "SSD1315.h"
#include "stm32h7xx_hal.h"
#include "stm32h7xx_hal_def.h"
#include "stm32h7xx_hal_i2c.h"


HAL_StatusTypeDef SSD1315_SendCommand(I2C_HandleTypeDef *hi2c, uint8_t command)
{
    uint8_t data[2];

    data[0] = 0x00;
    data[1] = command;

    return HAL_I2C_Master_Transmit(hi2c, SSD1315_I2C_ADDR, data, 2, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SSD1315_SendCommandWithParameter(I2C_HandleTypeDef *hi2c, uint8_t command, uint8_t parameter)
{
    uint8_t data[3];
    data[0] = 0x00;
    data[1] = command;
    data[2] = parameter;

    return HAL_I2C_Master_Transmit(hi2c, SSD1315_I2C_ADDR, data, 3, HAL_MAX_DELAY);
}

HAL_StatusTypeDef SSD1315_SendCommandWithParameters(I2C_HandleTypeDef *hi2c, uint8_t parameterAmount, uint8_t command, uint8_t *parameters)
{
    uint8_t data[parameterAmount + 2];
    data[0] = 0x00;
    data[1] = command;

    for(uint8_t i = 0; i < parameterAmount; ++i)
    {
        data[i + 2] = parameters[i];
    }

    return HAL_I2C_Master_Transmit(hi2c, SSD1315_I2C_ADDR, data, (parameterAmount + 2), HAL_MAX_DELAY);
}

HAL_StatusTypeDef SSD1315_SendData(I2C_HandleTypeDef *hi2c, uint8_t *data, uint16_t bytes)
{
    uint8_t pixelData[SSD1315_CHUNK_SIZE + 1];
    pixelData[0] = 0x40;

    uint16_t chunkSize = 0;
    uint16_t bytesSent = 0;

    while(bytesSent < bytes) // Outer loop for sending every byte
    {
        chunkSize = bytes - bytesSent;

        if (chunkSize > SSD1315_CHUNK_SIZE)
        {
            chunkSize = SSD1315_CHUNK_SIZE;
        }

        for(uint16_t i = 0; i < chunkSize; ++i)
        {
            pixelData[i + 1] = data[bytesSent + i];
        }
        HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, SSD1315_I2C_ADDR, pixelData, (chunkSize + 1), HAL_MAX_DELAY);

        if(status != HAL_OK)
        {
            return status;
        }

        bytesSent += chunkSize;
    }

    return HAL_OK;
}

HAL_StatusTypeDef SSD1315_ClearDisplay(I2C_HandleTypeDef *hi2c)
{
    HAL_StatusTypeDef status = SSD1315_SetAddressRange(hi2c);

    if (status != HAL_OK)
        return status;

    uint8_t clearBuffer[1024] = {0};

    return SSD1315_SendData(hi2c, clearBuffer, 1024);
}

HAL_StatusTypeDef SSD1315_DisplayON(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommand(hi2c, SSD1315_DISPLAY_ON);
}

HAL_StatusTypeDef SSD1315_DisplayOFF(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommand(hi2c, SSD1315_DISPLAY_OFF);
}

HAL_StatusTypeDef SSD1315_ConfigChargePump(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_SET_CHARGE_PUMP, SSD1315p_SET_CHARGE_PUMP_MIN);
}

HAL_StatusTypeDef SSD1315_ConfigDisplayClock(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_SET_DISPLAY_CLOCK, SSD1315p_DISPLAY_CLOCK_DEFAULT);
}

HAL_StatusTypeDef SSD1315_ConfigMUX(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_MULTIPLEX_RATIO, SSD1315p_MULTIPLEX_64);
}

HAL_StatusTypeDef SSD1315_SetDisplayOffset(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_SET_DISPLAY_OFFSET, SSD1315p_DISPLAY_OFFSET_VALUE);
}

HAL_StatusTypeDef SSD1315_SetStartLine(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommand(hi2c, SSD1315_SET_STARTING_LINE);
}

HAL_StatusTypeDef SSD1315_SetSegmentRemap(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommand(hi2c, SSD1315_SET_SEGMENT_REMAP);
}

HAL_StatusTypeDef SSD1315_COMScanDirection(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommand(hi2c, SSD1315_COM_SCAN_DIRECTION);
}

HAL_StatusTypeDef SSD1315_SetCOMPinConfig(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_SET_COM_PIN_CONFIG, SSD1315p_SET_COM_PIN_HARDWARE);
}

HAL_StatusTypeDef SSD1315_SetContrastConfig(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_SET_CONTRAST, SSD1315p_CONTRAST_RESET);
}

HAL_StatusTypeDef SSD1315_SetPreChargePeriod(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_Set_PRE_CHARGE_PERIOD, SSD1315p_PRE_CHARGE_RESET);
}

HAL_StatusTypeDef SSD1315_VCOMHSelect(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_VCOMH_SELECT, SSD1315p_VCOMH_LEVEL);
}

HAL_StatusTypeDef SSD1315_SetMemoryAddressingMode(I2C_HandleTypeDef *hi2c)
{
    return SSD1315_SendCommandWithParameter(hi2c, SSD1315_SET_MEMORY_ADDRESSING_MODE, SSD1315p_HORIZONTAL_ADDRESSING_MODE);
}

HAL_StatusTypeDef SSD1315_SetAddressRange(I2C_HandleTypeDef *hi2c)
{
    uint8_t columnParameters[2];
    columnParameters[0] = SSD1315p_COLUMN_START_ADDRESS;
    columnParameters[1] = SSD1315p_COLUMN_END_ADDRESS;

    HAL_StatusTypeDef columnStatus = SSD1315_SendCommandWithParameters(hi2c, 2, SSD1315_SET_COLUMN_ADDRESS, columnParameters);
    if(columnStatus != HAL_OK)
    return columnStatus;

    uint8_t pageParameters[2];
    pageParameters[0] = SSD1315p_PAGE_START_ADDRESS;
    pageParameters[1] = SSD1315p_PAGE_END_ADDRESS;

    HAL_StatusTypeDef pageStatus = SSD1315_SendCommandWithParameters(hi2c, 2, SSD1315_SET_PAGE_ADDRESS, pageParameters);
    if(pageStatus != HAL_OK)
    return pageStatus;

    return HAL_OK;
}

HAL_StatusTypeDef SSD1315_Init(I2C_HandleTypeDef *hi2c)
{
    // Failing to find a way to use RES#, I'm remaking it step by step. (p. 24)
    // Returning errors one by one so I can check every step and every function

    HAL_Delay(20); // Wait for VDD to become stable
    
    HAL_StatusTypeDef e1 = SSD1315_DisplayOFF(hi2c); // Turn off display during configuration
    if(e1 != HAL_OK)
    return e1;

    HAL_StatusTypeDef e2 = SSD1315_ConfigChargePump(hi2c); // Charge Pump config
    if(e2 != HAL_OK)
    return e2;

    HAL_StatusTypeDef e3 = SSD1315_ConfigDisplayClock(hi2c); // Display Clock config
    if(e3 != HAL_OK)
    return e3;

    HAL_StatusTypeDef e4 = SSD1315_ConfigMUX(hi2c); // Config Multiplex Ratio
    if(e4 != HAL_OK)
    return e4;

    HAL_StatusTypeDef e5 = SSD1315_SetDisplayOffset(hi2c); // Set Display Offset
    if(e5 != HAL_OK)
    return e5;

    HAL_StatusTypeDef e6 = SSD1315_SetStartLine(hi2c); // Set Starting Line 
    if(e6 != HAL_OK)
    return e6;

    HAL_StatusTypeDef e7 = SSD1315_SetSegmentRemap(hi2c); // Set Segment Remapping
    if(e7 != HAL_OK)
    return e7;

    HAL_StatusTypeDef e8 = SSD1315_COMScanDirection(hi2c); // Set COM Scan Direction
    if(e8 != HAL_OK)
    return e8;

    HAL_StatusTypeDef e9 = SSD1315_SetCOMPinConfig(hi2c); // Set COM Pin config
    if(e9 != HAL_OK)
    return e9;

    HAL_StatusTypeDef e10 = SSD1315_SetContrastConfig(hi2c); // Set Contrast config
    if(e10 != HAL_OK)
    return e10;

    HAL_StatusTypeDef e11 = SSD1315_SetPreChargePeriod(hi2c); // Set pre-charge period
    if(e11 != HAL_OK)
    return e11;

    HAL_StatusTypeDef e12 = SSD1315_VCOMHSelect(hi2c); // VCOMH Select
    if(e12 != HAL_OK)
    return e12;

    HAL_StatusTypeDef e13 = SSD1315_SetMemoryAddressingMode(hi2c); // Set Memory Adressing Mode
    if(e13 != HAL_OK)
    return e13;

    HAL_StatusTypeDef e14 = SSD1315_SetAddressRange(hi2c); // Set Memory Adress Range
    if(e14 != HAL_OK)
    return e14;

    HAL_StatusTypeDef e15 = SSD1315_ClearDisplay(hi2c); // Clear Display
    if(e15 != HAL_OK)
    return e15;

    HAL_StatusTypeDef e16 = SSD1315_DisplayON(hi2c); // Turn on display after everything is set up
    if(e16 != HAL_OK)
    return e16;

    return HAL_OK; // If no error, everything should be okay
}