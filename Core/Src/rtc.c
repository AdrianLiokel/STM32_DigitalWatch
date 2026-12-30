#include "rtc.h"
#include "stm32h723xx.h"
#include "stm32h7xx_hal_def.h"
#include "stm32h7xx_hal_rtc.h"

WatchTime RTC_ReadTime()
{
    RTC_TimeTypeDef timeData;
    HAL_StatusTypeDef result = HAL_RTC_GetTime(&hrtc, &timeData, RTC_FORMAT_BIN);

    if(result == HAL_OK)
    {
        WatchTime watchTime = {timeData.Hours, timeData.Minutes, timeData.Seconds};

        return watchTime;
    }

    WatchTime failure = {0};
    return failure;
}

WatchDate RTC_ReadDate()
{
    // Apparently there's a Shadow Register, so I'm calling this here. 
    // Might be a way to ommit this call.
    RTC_TimeTypeDef timeData;
    HAL_RTC_GetTime(&hrtc, &timeData, RTC_FORMAT_BIN);

    // The "real" function starts here
    RTC_DateTypeDef dateData;
    HAL_StatusTypeDef result = HAL_RTC_GetDate(&hrtc, &dateData, RTC_FORMAT_BIN);
    
    if (result == HAL_OK)
    {
        WatchDate watchDate = {dateData.Year, dateData.Month, dateData.Date, dateData.WeekDay};

        return watchDate;
    }

    WatchDate failure = {0};
    return failure;
}

HAL_StatusTypeDef RTC_SetTime(WatchTime time)
{
    RTC_TimeTypeDef timeData = {time.hours, time.minutes, time.seconds};

    return HAL_RTC_SetTime(&hrtc, &timeData, RTC_FORMAT_BIN);
}

HAL_StatusTypeDef RTC_SetDate(WatchDate date)
{
    RTC_DateTypeDef dateData = {date.weekday, date.month, date.date, date.year};

    return HAL_RTC_SetDate(&hrtc, &dateData, RTC_FORMAT_BIN);
}