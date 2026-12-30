# STM32 Digital watch

A custom digital watch application developed in C using the STM32H723ZG Nucleo board and an SSD1315 OLED display.

## Features

- Real-time clock (RTC)
- Time and date display
- Adjustable time and date
- Interrupt-driven button handling
- Button debouncing

## Hardware

- STM32 Nucleo-H723ZG
- SSD1315 128x64 OLED display
- Three push buttons

## Software

- C
- STM32 HAL
- STM32CubeMX
- Visual Studio Code
- CMake

## Project Structure

- `app.c` - High-level application functions that determines what to display based on the current application state.
- `buttons.c` - Button interrupts and event queue
- `rtc.c` - RTC reading and writing
- `SSD1315.c` - OLED display driver
- `SSD1315_graphics.c` - Low-level graphics functions that sets or clears pixels in the display framebuffer.

## Planned Features

- Alarm
- Stopwatch
- Countdown timer
- Menu navigation

## Project Goals

This project was created to learn embedded C programming, hardware communication, peripheral configuration and assembling a compact device that can be worn on the wrist.

## Build Instructions

Coming soon.