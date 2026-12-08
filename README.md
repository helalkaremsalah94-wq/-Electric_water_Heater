
# Electric Water Heater Control System

## Project Overview

This project is an Embedded Systems simulation of an Electric Water Heater using the ATmega32 microcontroller.

The system measures water temperature using an LM35 sensor and controls heating and cooling states according to the desired temperature.

The project is implemented using C language with HAL and MCAL driver layers and simulated using Proteus.

## Hardware Components

- ATmega32 Microcontroller
- LM35 Temperature Sensor
- Two-Digit Seven Segment Display
- Red LED for Heating indication
- Green LED for Cooling indication
- ON/OFF Push Button
- UP Push Button
- DOWN Push Button
- Internal EEPROM

## Main Features

- Temperature measurement using LM35.
- Temperature sampling every 100 ms.
- Calculation of the average of the last 10 temperature readings.
- Heating and cooling control using a ±5°C hysteresis range.
- Adjustable temperature setpoint from 35°C to 75°C.
- Temperature adjustment in 5°C steps.
- Default temperature setpoint of 60°C when EEPROM data is invalid.
- Saving and restoring the setpoint using internal EEPROM.
- Seven-segment display for current and set temperatures.
- Blinking display during temperature setting mode.
- Automatic exit from setting mode after 5 seconds without button presses.
- ON/OFF system control.

## Software Architecture

The project is organized into the following layers:

- **APP:** Application logic.
- **HAL:** Hardware Abstraction Layer drivers.
- **MCAL:** Microcontroller Abstraction Layer drivers.
- **main.c:** Main application entry point.
- **CONFIG.h:** Project configuration.

## Simulation

The project is simulated using Proteus.

LEDs are used to indicate the heating and cooling states instead of implementing the actual heating and cooling power elements.

## Microcontroller Configuration

- Microcontroller: ATmega32
- CPU Frequency: 16 MHz
- Programming Language: Embedded C

## Author

Electric Water Heater Embedded Systems Project
