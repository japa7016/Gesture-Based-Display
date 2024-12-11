[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/FH9k248A)
[![Open in Visual Studio Code](https://classroom.github.com/assets/open-in-vscode-2e0aaae1b6195c2367325f4f02e2d04e9abb55f0b24a779b69b11b9e10269abc.svg)](https://classroom.github.com/online_ide?assignment_repo_id=17379684&assignment_repo_type=AssignmentRepo)
# Gesture-Controlled Display Project

## Project Overview
This project enables gesture-controlled navigation and selection via a ZX Distance and Gesture Sensor, an STM32 Nucleo M0 Microcontroller (STM32F091RC), and a 20x4 I2C Display Monitor. Users can scroll through a menu by swiping left or right and select items using specific gestures, with real-time feedback displayed on the LCD.

## Features
- **Gesture-Controlled Navigation**: Navigate through menu options by swiping left or right.
- **Gesture-Based Selection**: Select items from the menu based on specific gestures.
- **Real-Time Feedback**: Immediate visual feedback on the I2C display after each gesture.

## Technologies Used
- **ZX Distance and Gesture Sensor**: Detects gestures for navigation and selection.
- **STM32 Nucleo M0 Microcontroller (STM32F091RC)**: Processes gesture data and controls the LCD.
- **I2C Display Monitor (20x4)**: Displays menu options and user feedback.
- **I2C Protocol**: Enables communication between the STM32 and the display.

## File Structure
- **i2c.c**: Bit-banging implementation for I2C communication.
- **lcd.c**: Handles LCD display commands and data.
- **state.c**: Implements state machine for gesture detection and LCD updates.
- **zx.c**: Interfaces with the ZX Distance and Gesture Sensor.
- **test.c**: Includes test functions for I2C, ZX sensor, and LCD functionality.

## Setup and Usage
1. **Hardware Setup**: Connect the ZX Gesture Sensor and the I2C Display Monitor to the STM32 Nucleo M0.
2. **Software Setup**: Flash the firmware to the STM32 using STM32CubeProgrammer or a compatible tool.
3. **Usage**: After powering on, use gestures to navigate through the menu and select options.

## Testing
Run the test functions in `test.c` to verify the correct operation of the I2C communication, ZX sensor, and LCD functionality.

## Conclusion
This project demonstrates how to implement gesture control for menu navigation using I2C communication and a state machine, providing a real-time interactive system.
