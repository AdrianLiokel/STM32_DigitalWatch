#ifndef APP_H
#define APP_H

// Includes
#include "SSD1315_graphics.h"
#include <stdio.h>

// Screen definitions
typedef enum
{
    SCREEN_MAIN,
    SCREEN_ALARM,

    SCREEN_LAST
} CurrentScreen;

// Application status
typedef enum
{
    APP_NORMAL,
    APP_CHANGE
} AppState;

// Modes for selecting an item or editing its value.
typedef enum
{
    CHANGE_SELECT,
    CHANGE_EDIT
} ChangeMode;

// Editable fields on Main Screen
typedef enum
{
    FIELD_HOURS,
    FIELD_MINUTES,
    FIELD_WEEKDAY,
    FIELD_DATE,
    FIELD_MONTH,
    FIELD_YEAR
    
} SelectedField;

// Main Screen State Machine
typedef enum
{
    MAIN_ITEM_TIME,
    MAIN_ITEM_DATE
} MainItem;


// Functions
void App_Draw();
void App_Update();

#endif