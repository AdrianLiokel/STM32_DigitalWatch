#ifndef BUTTONS_H
#define BUTTONS_H

typedef enum
{
    BUTTON_NONE,
    BUTTON_DECREASE,
    BUTTON_CONFIRM,
    BUTTON_INCREASE
} Button;

Button Buttons_GetEvent();

#endif