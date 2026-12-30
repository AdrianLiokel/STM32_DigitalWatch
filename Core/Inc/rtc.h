#ifndef RTC_H
#define RTC_H

#include <stdint.h>
#include "stm32h7xx_hal.h"

extern RTC_HandleTypeDef hrtc;

// Structs
typedef struct
{
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
} WatchTime;

typedef struct
{
    uint8_t year;
    uint8_t month;
    uint8_t date;
    uint8_t weekday;
} WatchDate;

// Functions
WatchTime RTC_ReadTime();
WatchDate RTC_ReadDate();

HAL_StatusTypeDef RTC_SetTime(WatchTime time);
HAL_StatusTypeDef RTC_SetDate(WatchDate date);

#endif