#include "buttons.h"
#include "main.h"
#include <stdint.h>

// Defines
#define BUTTON_QUEUE_SIZE 8
#define DEBOUNCE_MS 300

// Queue event storage
static volatile Button buttonQueue[BUTTON_QUEUE_SIZE];

// Variables for handling buttons
static volatile uint8_t writeIndex = 0;
static volatile uint8_t readIndex = 0;

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    uint8_t nextWriteIndex = (writeIndex + 1) % BUTTON_QUEUE_SIZE;

    Button pressedButton = BUTTON_NONE;

    // Continue to add buttons as "else if"
    if (GPIO_Pin == button_increase_Pin)
    {
        pressedButton = BUTTON_INCREASE;
    }

    else if (GPIO_Pin == button_decrease_Pin)
    {
        pressedButton = BUTTON_DECREASE;
    }

    else if (GPIO_Pin == button_confirm_Pin)
    {
        pressedButton = BUTTON_CONFIRM;
    }

    if (pressedButton == BUTTON_NONE)
    return;

    // Debouncing Logic
    uint32_t now = HAL_GetTick();
    static uint32_t lastTick = 0;

    if ((now - lastTick) < DEBOUNCE_MS)
    {
        return;
    }
    lastTick = now;
    // Debouncing Logic over

    if(nextWriteIndex != readIndex)
    {
        buttonQueue[writeIndex] = pressedButton;
        writeIndex = nextWriteIndex;
    }
}

Button Buttons_GetEvent()
{
    // Check if queue is empty
    if (writeIndex == readIndex)
        return BUTTON_NONE; 

    // Handle reading of button
    Button pressedButton = buttonQueue[readIndex];
    readIndex = (readIndex + 1) % BUTTON_QUEUE_SIZE;

    return pressedButton;
}