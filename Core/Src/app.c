#include "app.h"
#include "SSD1315_graphics.h"
#include "bitmaps.h"
#include "buttons.h"
#include "rtc.h"
#include "stm32h723xx.h"
#include "stm32h7xx_hal_rtc.h"
#include <stdbool.h>
#include <stdint.h>

// Defines
#define BLINK_INTERVAL 500

// Variables
static CurrentScreen currentScreen = SCREEN_MAIN;
static AppState appState = APP_NORMAL;
static ChangeMode changeMode = CHANGE_SELECT;
static SelectedField selectedField = FIELD_HOURS;
static MainItem mainItem = MAIN_ITEM_TIME;
static WatchTime editTime;
static WatchDate editDate;
static uint32_t lastBlinkTime = 0;
static bool crossVisible = false;
static uint8_t crossX = 12;
static uint8_t crossY = 27;

static char timeString[6];
static char dateString[11];

static char weekdayString[7][4] = 
{ "MON", "TUE",  "WED", 
  "THU", "FRI", "SAT", "SUN"};

static char monthString [12][4] =
{ "JAN", "FEB", "MAR", "APR",
  "MAY", "JUN", "JUL", "AUG",
  "SEP", "OCT", "NOV", "DEC"};

// Functions
static void App_HandleNormal(Button pressedButton); // Handles the "idle state" and changing screens
static void App_HandleChange(Button pressedButton); // Handles changings of values and 
                                                    // what to displays etc.

static uint8_t GetDaysInMonth(uint8_t month, uint8_t year); // Sets max date for current month
static void App_HandleTimeEdit(Button pressedButton); // Helper function for App_HandleChange()
static void App_HandleDateEdit(Button pressedButton); // Helper function for App_HandleChange()


static void App_HandleNormal(Button pressedButton)
{
        switch (pressedButton)
        {

            case BUTTON_DECREASE:
                        /*
            if (currentScreen == SCREEN_MAIN)
            {
                currentScreen = SCREEN_LAST - 1;
            }

            else
            {
                currentScreen = currentScreen - 1;
            }
            */
            break;

            case BUTTON_CONFIRM:
            appState = APP_CHANGE;
            return;


            case BUTTON_INCREASE:
                        /*
            if ((currentScreen + 1) == SCREEN_LAST)
            {
                currentScreen = SCREEN_MAIN;
            }

            else
            {
                currentScreen = currentScreen + 1;
            }
            */
            break; 
        }
}

static void App_HandleTimeEdit(Button pressedButton)
{
    if (pressedButton == BUTTON_CONFIRM)
    {
        if (selectedField == FIELD_MINUTES)
        {
            if(RTC_SetTime(editTime) == HAL_OK)
            {
                changeMode = CHANGE_SELECT;
                crossVisible = false;
                appState = APP_NORMAL;
            }
        }
        
        else
        {
            crossX = 102;
            selectedField = FIELD_MINUTES;
        }
    }

    if (pressedButton == BUTTON_INCREASE)
    {
        if (selectedField == FIELD_HOURS)
        {
            if (editTime.hours < 23)
            {
                ++editTime.hours;
            }

            else
            {
                editTime.hours = 00;
            }
        }

        else if (selectedField == FIELD_MINUTES)
        {
            if (editTime.minutes < 59)
            {
                ++editTime.minutes;
            }

            else
            {
                editTime.minutes = 00;
            }
        }
    }

    else if (pressedButton == BUTTON_DECREASE)
    {
        if (selectedField == FIELD_HOURS)
        {
            if (editTime.hours <= 0)
            {
                editTime.hours = 23;
            }

            else
            {
                --editTime.hours;
            }
        }

        else if (selectedField == FIELD_MINUTES)
        {
            if (editTime.minutes <= 0)
            {
                editTime.minutes = 59;
            }

            else
            {
                --editTime.minutes;
            }
        }
    }
}

static uint8_t GetDaysInMonth(uint8_t month, uint8_t year)
{
    if(month != 0 && month <= 12)
    {
        switch (month)
        {
            // January
            case 1: return 31;
            
            // February, leap year first
            case 2:
            if (year % 4 == 0) {return 29;}
            else {return 28;}
        
            // March
            case 3: return 31;

            // April
            case 4: return 30;

            // May
            case 5: return 31;

            // June
            case 6: return 30;

            // July
            case 7: return 31;

            // August
            case 8: return 31;

            // September
            case 9: return 30;

            // October
            case 10: return 31;

            // November
            case 11: return 30;

            // December
            case 12: return 31;
        }
    }

    // Fail state
    return 31;
}

static void App_HandleDateEdit(Button pressedButton)
{
    if (pressedButton == BUTTON_CONFIRM)
    {
        if (selectedField == FIELD_WEEKDAY)
        {
            crossX = 60;
            selectedField = FIELD_DATE;
        }

        else if(selectedField == FIELD_DATE)
        {
            crossX = 92;
            selectedField = FIELD_MONTH;
        }

        else if (selectedField == FIELD_MONTH)
        {
            selectedField = FIELD_YEAR;
        }

        else if(selectedField == FIELD_YEAR)
        {
            uint8_t maxDays = GetDaysInMonth(editDate.month, editDate.year);
            if (editDate.date > maxDays)
            {
                editDate.date = maxDays;
            }

            if(RTC_SetDate(editDate) == HAL_OK)
            {
                changeMode = CHANGE_SELECT;
                crossVisible = false;
                appState = APP_NORMAL;
            }   
        }
    }

    else if (pressedButton == BUTTON_INCREASE)
    {
        if (selectedField == FIELD_WEEKDAY)
        {
            if (editDate.weekday < 7)
            {
                ++editDate.weekday;
            }
            
            else
            {
                // Monday = 1
                editDate.weekday = 1; 
            }
        }

        else if(selectedField == FIELD_DATE)
        {
            if(editDate.date < 31)
            {
                ++editDate.date;
            }

            else
            {
                editDate.date = 01;
            }
        }

        else if (selectedField == FIELD_MONTH)
        {
            if(editDate.month < 12)
            {
                ++editDate.month;
            }

            else
            {
                editDate.month = 01;
            }
        }

        else if(selectedField == FIELD_YEAR)
        {
            if (editDate.year < 99)
            {
                ++editDate.year;
            }

            else
            {
                editDate.year = 0;
            }
        }
    }

    else if (pressedButton == BUTTON_DECREASE)
    {
        if (selectedField == FIELD_WEEKDAY)
        {
            if (editDate.weekday <= 1)
            {
                editDate.weekday = 7;
            }

            else
            {
                --editDate.weekday;
            }
        }

        else if (selectedField == FIELD_DATE)
        {
            if(editDate.date <= 1)
            {
                editDate.date = 31;
            }

            else
            {
                --editDate.date;
            }
        }

        else if (selectedField == FIELD_MONTH)
        {
            if(editDate.month <= 1)
            {
                editDate.month = 12;
            }

            else
            {
                --editDate.month;
            }
        }

        else if (selectedField == FIELD_YEAR)
        {
            if(editDate.year <= 0)
            {
                editDate.year = 99;
            }

            else
            {
                --editDate.year;
            }
        }
    }
}

static void App_HandleChange(Button pressedButton)
{
    switch(currentScreen)
    {
        case SCREEN_MAIN:
        if(changeMode == CHANGE_SELECT)
        {
            if(pressedButton == BUTTON_INCREASE || pressedButton == BUTTON_DECREASE)
            {
                mainItem = (mainItem == MAIN_ITEM_TIME) ? MAIN_ITEM_DATE : MAIN_ITEM_TIME;
            }

            else if(pressedButton == BUTTON_CONFIRM)
            {
                if (mainItem == MAIN_ITEM_TIME)
                {
                    selectedField = FIELD_HOURS;

                    crossX = 12;
                    crossY = 27;

                    editTime = RTC_ReadTime();
                    changeMode = CHANGE_EDIT;
                }

                else if (mainItem == MAIN_ITEM_DATE)
                {
                    selectedField = FIELD_WEEKDAY;

                    crossX = 30;
                    crossY = 40;

                    editDate = RTC_ReadDate();
                    changeMode = CHANGE_EDIT;
                }
            }
        }

        else if (changeMode == CHANGE_EDIT)
        {
            if(mainItem == MAIN_ITEM_TIME)
            {
                App_HandleTimeEdit(pressedButton);
            }

            else if(mainItem == MAIN_ITEM_DATE)
            {
                App_HandleDateEdit(pressedButton);
            }
        }

        return;

        case SCREEN_ALARM:
        return;
    }
}

void App_Draw()
{
    WatchTime time = RTC_ReadTime();
    WatchDate date = RTC_ReadDate();

    bool showYear = (appState == APP_CHANGE &&
                     changeMode == CHANGE_EDIT &&
                     mainItem == MAIN_ITEM_DATE &&
                     selectedField == FIELD_YEAR);
    

    if (appState == APP_CHANGE &&
    changeMode == CHANGE_EDIT &&
    mainItem == MAIN_ITEM_TIME)
    {
        time = editTime;
    }

    if (appState == APP_CHANGE &&
    changeMode == CHANGE_EDIT &&
    mainItem == MAIN_ITEM_DATE)
    {
        date = editDate;
    }

    if (crossVisible && !showYear)
    {
        SSD1315_DrawBitmap(crossX, crossY, 8, 10, bitmapCross);
    }
    
    if (showYear)
    {
        char yearString[5];

        snprintf(yearString, sizeof(yearString), "%04u",
                 2000 + date.year);

        SSD1315_DrawYear(yearString);
    }

    else
    {
        // Updating Time and drawing it if it's in the right mode
        if (time.hours < 24 && time.minutes < 60 &&
            !(appState == APP_CHANGE && mainItem == MAIN_ITEM_DATE))
        {
            snprintf(timeString, sizeof(timeString), "%02u:%02u", time.hours, time.minutes);
            SSD1315_DrawTime(timeString);
        }
    }

    // Updating Date and drawing it if it's in the right mode
    if (date.weekday >= 1 && date.weekday <= 7 &&
        date.date >= 1 && date.date <= 31 &&
        date.month >= 1 && date.month <= 12 &&
        !(appState == APP_CHANGE && mainItem == MAIN_ITEM_TIME))
    {
        snprintf(dateString, sizeof(dateString), "%s %02u %s",
        weekdayString[date.weekday - 1], date.date, monthString[date.month - 1]);
        SSD1315_DrawBottom(dateString);
    }

    SSD1315_DrawTop(68, true);
}

void App_Update()
{
    Button pressedButton = Buttons_GetEvent();

    uint32_t now = HAL_GetTick();

    // Non-Block Timing
    if (now - lastBlinkTime >= BLINK_INTERVAL &&
        appState == APP_CHANGE &&
        changeMode == CHANGE_EDIT)
    {
        crossVisible = !crossVisible;
        lastBlinkTime = now;
    }

    if (pressedButton != BUTTON_NONE)
    {
        switch (appState)
        {
            case APP_NORMAL:
            App_HandleNormal(pressedButton);
            return;

            case APP_CHANGE:
            App_HandleChange(pressedButton);
            return;
        }
        
    }

    // If no button was pressed
    return;
}