#include "SSD1315_graphics.h"
#include "SSD1315.h"
#include "bitmaps.h"

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

// Variables
static uint8_t frameBuffer[SSD1315_BYTES_TO_PIXELS];

//Structs
typedef struct // For the DrawText helper function.
{
    const uint8_t *bitmap;
    uint8_t width;
    uint8_t height;
} CharacterBitmap;

// The ':' in the center of the time.
// I.E. 13:57
Rectangle colonTop = {60, 25, 64, 29};
Rectangle colonBottom = {60, 35, 64, 39};

// Functions
void SSD1315_SetPixel(uint8_t xAxis, uint8_t yAxis, bool onOff) 
{
    if(xAxis <= 127 && yAxis <= 63)
    {
        uint8_t pageNum = yAxis / 8; // Calculate the Page
        uint16_t indexNum = (pageNum * 128) + xAxis; // Calculate the byte within the frameBuffer
        uint8_t bitPos = yAxis % 8; // Calculate the bit position
        
        // Create Bit Mask
        uint8_t bitMask = (uint8_t)(1U << bitPos); // 1U keeps it unsigned

        // Turn pixel on or off
        if(onOff) 
        {
            frameBuffer[indexNum] |= bitMask; // turn on pixel
        }
        else 
        {
            frameBuffer[indexNum] &= (uint8_t)~bitMask; // turn off pixel
        }
    }
}

// Handles the Bresenham algorithm. Helper function
// Drawing a Diagonal Line
static void SSD1315_DrawDiagonalLine(uint8_t xStart, uint8_t yStart, uint8_t xEnd, uint8_t yEnd);
static void SSD1315_DrawDiagonalLine(uint8_t xStart, uint8_t yStart, uint8_t xEnd, uint8_t yEnd)
{
    // Setting the starting pixel
    SSD1315_SetPixel(xStart, yStart, true);

    // Creating flexibility in how the algorithm preforms.
    int16_t bigDistance;
    int16_t smallDistance;

    uint8_t xDistance = abs((int)xEnd - (int)xStart);
    uint8_t yDistance = abs((int)yEnd - (int)yStart);

    if (xDistance < yDistance)
    {
        bigDistance = yDistance;
        smallDistance = xDistance;
    }
    else
    {
        bigDistance = xDistance;
        smallDistance = yDistance;
    }

    // Cheking if the line is moving up or down
    int8_t xStep = 1;
    int8_t yStep = 1;

    if (xStart > xEnd)
        xStep = -1;

    if (yStart > yEnd)
        yStep = -1;

    // Determine which axis is Big
    bool xIsBig = xDistance >= yDistance;

    // Track current coordinates
    int16_t currentX = xStart;
    int16_t currentY = yStart;

    // The actual algorithm begins here
    int16_t error = bigDistance - smallDistance;

    for(uint16_t i = 0; i < bigDistance; ++i)
    {
        int16_t e2 = error * 2;

        if(e2 > -smallDistance) // Always move big
        {
            if (xIsBig)
                currentX += xStep;
            else
                currentY += yStep;

            error -= smallDistance;
        }
        
        if (e2 < bigDistance) // Check if small should move
        {
            if (xIsBig)
                currentY += yStep;

            else
                currentX += xStep;

            error += bigDistance;
        }

        // Draw current pixel
        SSD1315_SetPixel((uint8_t)currentX, (uint8_t)currentY, true);
    }
}

void SSD1315_DrawLine(uint8_t xStart, uint8_t yStart, uint8_t xEnd, uint8_t yEnd)
{
    // Made the xSmall and xBig to have robustness against different directions
    // I.E. Up to Down is the same as Down to Up
    
    uint8_t xSmall = xStart;
    uint8_t xBig = xEnd;

    uint8_t ySmall = yStart;
    uint8_t yBig = yEnd;

    if(xStart == xEnd && yStart != yEnd) // Drawing a Vertical line
    {
        if(yStart < yEnd)
        {
            ySmall = yStart;
            yBig = yEnd;
        }
        if (yStart > yEnd) 
        {
            ySmall = yEnd;
            yBig = yStart;
        }

        for (uint8_t i = ySmall; i <= yBig; ++i)
        {
            SSD1315_SetPixel(xStart, i, true);
        }
    }

    if(yStart == yEnd && xStart != xEnd) // Drawing a Horizontal line
    {
        if(xStart < xEnd)
        {
            xSmall = xStart;
            xBig = xEnd;
        }
        if (xStart > xEnd)
        {
            xSmall = xEnd;
            xBig = xStart;
        }

        for (uint8_t i = xSmall; i <= xBig; ++i)
        {
            SSD1315_SetPixel(i, yStart, true);
        }
    }

    if(xStart == xEnd && yStart == yEnd) // If DrawLine results in 1 pixel
    {
        SSD1315_SetPixel(xStart, yStart, true);
    }

    if(xStart != xEnd && yStart != yEnd) // Drawing a Diagonal line
    {
        SSD1315_DrawDiagonalLine(xStart, yStart, xEnd, yEnd);
    }
}

void SSD1315_DrawRectangle(uint8_t xStart, uint8_t yStart, uint8_t xEnd, uint8_t yEnd)
{
    uint8_t xSmall;
    uint8_t xBig;
    uint8_t ySmall;
    uint8_t yBig;

    // Creating flexibility in coordinates
    if(xStart < xEnd)
    {
        xSmall = xStart;
        xBig = xEnd;
    }
    else
    {
        xSmall = xEnd;
        xBig = xStart;
    }

    if (yStart < yEnd)
    {
        ySmall = yStart;
        yBig = yEnd;
    }
    else
    {
        ySmall = yEnd;
        yBig = yStart;
    }

    SSD1315_DrawLine(xSmall, ySmall, xBig, ySmall); // 0,0 to 1,0
    SSD1315_DrawLine(xSmall, ySmall, xSmall, yBig); // 0,0 to 0,1
    SSD1315_DrawLine(xSmall, yBig, xBig, yBig); // 0,1 to 1,1
    SSD1315_DrawLine(xBig, ySmall, xBig, yBig); // 1,0 to 1,1
}

void SSD1315_FillRectangle(Rectangle *rectangle)
{
    if (rectangle == NULL)
    {
        return;
    }

    uint8_t xSmall;
    uint8_t xBig;
    uint8_t ySmall;

    // Calculating width
    if(rectangle->xStart < rectangle->xEnd)
    {
        xSmall = rectangle->xStart;
        xBig = rectangle->xEnd;
    }
    else
    {
        xSmall = rectangle->xEnd;
        xBig = rectangle->xStart;
    }

    // Calculating height
    uint8_t height;
    if(rectangle->yStart < rectangle->yEnd)
    {
        height = (rectangle->yEnd - rectangle->yStart) + 1;
        ySmall = rectangle->yStart;
    }
    else
    {
        height = (rectangle->yStart - rectangle->yEnd) + 1;
        ySmall = rectangle->yEnd;
    }

    // Filling the rectangle, with flexibility
    for (uint8_t i = 0; i < height; ++i)
    {
        SSD1315_DrawLine(xSmall, (ySmall + i), xBig, (ySmall + i));
    }
}

void SSD1315_DrawBitmap(uint8_t x, uint8_t y, uint8_t width, uint8_t height, const uint8_t *bitmap)
{
    if (bitmap == NULL)
    {
        return;
    }

    uint8_t bytesPerRow = (width + 7) / 8;

    for (uint8_t yi = 0; yi < height; ++yi)
    {
        for (uint8_t xi = 0; xi < width; ++xi)
        {
            uint16_t byteIndex = yi * bytesPerRow + (xi/8);
            uint8_t bitmapByte = bitmap[byteIndex];
            uint8_t bitPosition = 7 - (xi % 8);
            uint8_t mask = (1U << bitPosition);

            bool pixelOn = (bitmapByte & mask) != 0;

            // Making sure it doesn't overflow when we paste it to the screen
            uint16_t screenX = (uint16_t)x + xi;
            uint16_t screenY = (uint16_t)y + yi;

            if (screenX < 128 && screenY < 64)
            {
                SSD1315_SetPixel(screenX, screenY, pixelOn);
            }
        }
    }
}

//Draw Text helper function
static CharacterBitmap SSD1315_GetCharacterBitmap(char character)
{
    CharacterBitmap result = {NULL, 0, 0};

    switch (character)
    {
        // Letters
        case 'A':
            result = (CharacterBitmap){bitmapA, 8, 10};
            break;

        case 'B':
            result = (CharacterBitmap){bitmapB, 8, 10};
            break;

        case 'C':
            result = (CharacterBitmap){bitmapC, 8, 10};
            break;

        case 'D':
            result = (CharacterBitmap){bitmapD, 8, 10};
            break;

        case 'E':
            result = (CharacterBitmap){bitmapE, 8, 10};
            break;

        case 'F':
            result = (CharacterBitmap){bitmapF, 8, 10};
            break;

        case 'G':
            result = (CharacterBitmap){bitmapG, 8, 10};
            break;

        case 'H':
            result = (CharacterBitmap){bitmapH, 8, 10};
            break;

        case 'I':
            result = (CharacterBitmap){bitmapI, 8, 10};
            break;

        case 'J':
            result = (CharacterBitmap){bitmapJ, 8, 10};
            break;

        case 'L':
            result = (CharacterBitmap){bitmapL, 8, 10};
            break;

        case 'M':
            result = (CharacterBitmap){bitmapM, 8, 10};
            break;

        case 'N':
            result = (CharacterBitmap){bitmapN, 8, 10};
            break;

        case 'O':
            result = (CharacterBitmap){bitmapO, 8, 10};
            break;

        case 'P':
            result = (CharacterBitmap){bitmapP, 8, 10};
            break;

        case 'R':
            result = (CharacterBitmap){bitmapR, 8, 10};
            break;

        case 'S':
            result = (CharacterBitmap){bitmapS, 8, 10};
            break;

        case 'T':
            result = (CharacterBitmap){bitmapT, 8, 10};
            break;

        case 'U':
            result = (CharacterBitmap){bitmapU, 8, 10};
            break;

        case 'V':
            result = (CharacterBitmap){bitmapV, 8, 10};
            break;

        case 'W':
            result = (CharacterBitmap){bitmapW, 10, 10};
            break;

        case 'Y':
            result = (CharacterBitmap){bitmapY, 8, 10};
            break;


        // Numbers
        case '0':
            result = (CharacterBitmap){bitmap0small, 8, 10};
            break;

        case '1':
            result = (CharacterBitmap){bitmap1small, 8, 10};
            break;

        case '2':
            result = (CharacterBitmap){bitmap2small, 8, 10};
            break;

        case '3':
            result = (CharacterBitmap){bitmap3small, 8, 10};
            break;

        case '4':
            result = (CharacterBitmap){bitmap4small, 8, 10};
            break;

        case '5':
            result = (CharacterBitmap){bitmap5small, 8, 10};
            break;

        case '6':
            result = (CharacterBitmap){bitmap6small, 8, 10};
            break;

        case '7':
            result = (CharacterBitmap){bitmap7small, 8, 10};
            break;

        case '8':
            result = (CharacterBitmap){bitmap8small, 8, 10};
            break;

        case '9':
            result = (CharacterBitmap){bitmap9small, 8, 10};
            break;


        // Space
        case ' ':
            result = (CharacterBitmap){NULL, 4, 10};
            break;


        // Unsupported character
        default:
            break;
    }

    return result;
}

uint16_t SSD1315_DrawText(uint8_t y, const char *text)
{
    if (text == NULL)
    {
        return 0;
    }

    //Calculating the text width
    uint16_t textWidth = 0;

    for (uint8_t i = 0; text[i] != '\0'; ++i)
    {
        CharacterBitmap character = SSD1315_GetCharacterBitmap(text[i]);
        textWidth += character.width;
    }

    if (textWidth > 128)
    {
        return 0;
    }

    // Centering the text
    uint8_t x = (128 - textWidth) / 2;

    for (uint8_t i = 0; text[i] != '\0'; ++i)
    {
        CharacterBitmap character = SSD1315_GetCharacterBitmap(text[i]);

        if (character.bitmap != NULL)
        {
            SSD1315_DrawBitmap(x, y,
                           character.width,
                           character.height,
                           character.bitmap);
        }

        x += character.width;
    }

    return textWidth;
}

void SSD1315_ClearArea(const Rectangle *rectangle)
{
    if (rectangle == NULL)
    {
        return;
    }

    for (uint8_t y = rectangle->yStart; y <= rectangle->yEnd; y++)
    {
        for (uint8_t x = rectangle->xStart; x <= rectangle->xEnd; x++)
        {
            SSD1315_SetPixel(x, y, false);
        }
    }
}

void SSD1315_DrawTop(uint8_t batteryPercentage, bool alarmActive)
{
    // Alarm icon
    Rectangle alarmIcon = {2, 1, 10, 9};
    if (alarmActive)
    {
        SSD1315_DrawBitmap(2, 1, 9, 9, bitmapAlarm);
    }
    else
    {
        SSD1315_ClearArea(&alarmIcon);
    }

        // Prevent invalid battery percentages
    if (batteryPercentage > 99)
        batteryPercentage = 99;

    // Clearing the area first, then printing numbers.
    Rectangle percentageArea = {77, 0, 94, 10};
    SSD1315_ClearArea(&percentageArea);
    
    // Battery percentage (currently hardcoded to 68%)
    SSD1315_DrawBitmap(77, 0, 8, 10, bitmap6small);
    SSD1315_DrawBitmap(86, 0, 8, 10, bitmap8small);
    SSD1315_DrawBitmap(95, 1, 9, 9, bitmapPercentage);

    // Battery outline
    SSD1315_DrawBitmap(110, 1, 16, 9, bitmapBattery);

    // Battery filling rectangles
    Rectangle batteryBars[4] = {
        {112, 3, 113, 7},
        {115, 3, 116, 7},
        {118, 3, 119, 7},
        {121, 3, 122, 7}
    };

    // Calculate number of bars to fill
    uint8_t filledBars = (batteryPercentage + 24) / 25;

    // Clear all battery bars first
    for (uint8_t i = 0; i < 4; i++)
    {
        SSD1315_ClearArea(&batteryBars[i]);
    }

    // Fill the required number of bars
    for (uint8_t i = 0; i < filledBars; i++)
    {
        SSD1315_FillRectangle(&batteryBars[i]);
    }

    // Horizontal divider
    SSD1315_DrawLine(0, 11, 127, 11);
}

// Draw Time helper function
static const uint8_t *SSD1315_GetLargeDigitBitmap(char digit)
{
    switch (digit)
    {
        case '0': return bitmap0large;
        case '1': return bitmap1large;
        case '2': return bitmap2large;
        case '3': return bitmap3large;
        case '4': return bitmap4large;
        case '5': return bitmap5large;
        case '6': return bitmap6large;
        case '7': return bitmap7large;
        case '8': return bitmap8large;
        case '9': return bitmap9large;

        default: return NULL;
    }
}

void SSD1315_DrawTime(const char *time)
{
    if (time == NULL)
    {
        return;
    }

    Rectangle middlePart = {23, 21, 101, 43};
    SSD1315_ClearArea(&middlePart);

    const uint8_t *timeArray[5];

    for (uint8_t i = 0; i < 5; ++i)
    {
        timeArray[i] = SSD1315_GetLargeDigitBitmap(time[i]);
    }

    SSD1315_DrawBitmap(24, 22, 16, 20, timeArray[0]);
    SSD1315_DrawBitmap(40, 22, 16, 20, timeArray[1]);

    SSD1315_FillRectangle(&colonTop);
    SSD1315_FillRectangle(&colonBottom);

    SSD1315_DrawBitmap(68, 22, 16, 20, timeArray[3]);
    SSD1315_DrawBitmap(84, 22, 16, 20, timeArray[4]);
}

void SSD1315_DrawBottom(const char *date)
{
    if(date == NULL)
    {
        return;
    }

    #define PADDING 2;

    // Clearing the bottom
    Rectangle bottomPart ={0, 50, 127, 50};
    SSD1315_ClearArea(&bottomPart);

    uint16_t x = SSD1315_DrawText(53, date);
    uint8_t xStart = ((128 - x) / 2) - PADDING;
    uint8_t xEnd = xStart + x + PADDING;


    SSD1315_DrawLine(xStart, 51, xEnd, 51); // Vertical line
    SSD1315_DrawLine(xStart, 51, xStart, 63);
    SSD1315_DrawLine(xEnd, 51, xEnd, 63);
}

void SSD1315_DrawYear(const char *year)
{
    if(year == NULL)
    {
        return;
    }

    Rectangle middlePart = {23, 21, 101, 43};
    SSD1315_ClearArea(&middlePart);

    const uint8_t *yearArray[4];

    for (uint8_t i = 0; i < 4; ++i)
    {
        yearArray[i] = SSD1315_GetLargeDigitBitmap(year[i]);
    }

    SSD1315_DrawBitmap(32, 22, 16, 20, yearArray[0]);
    SSD1315_DrawBitmap(48, 22, 16, 20, yearArray[1]);
    SSD1315_DrawBitmap(64, 22, 16, 20, yearArray[2]);
    SSD1315_DrawBitmap(80, 22, 16, 20, yearArray[3]);
}

void ClearBuffer()
{
    memset(frameBuffer, 0, SSD1315_BYTES_TO_PIXELS);
}

HAL_StatusTypeDef SSD1315_UpdateScreen(I2C_HandleTypeDef *hi2c)
{
    HAL_StatusTypeDef status;

    status = SSD1315_SetAddressRange(hi2c);
    if (status != HAL_OK)
    return status;

    return SSD1315_SendData(hi2c, frameBuffer, SSD1315_BYTES_TO_PIXELS);  
}