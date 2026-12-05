
# ESP32 Based Vehicle Access Control System Using Mobile Application

## Project Overview
This project presents an ESP32-based vehicle access control system using an Android mobile application. It allows users to control vehicle locking and unlocking through Bluetooth communication.

The system uses an ESP32 microcontroller to receive commands from the Android application and control a servo motor, LEDs, and a buzzer.

## Objectives
- To develop a mobile-based vehicle access control system.
- To provide password-based vehicle authentication.
- To control vehicle locking and unlocking using Bluetooth.
- To improve convenience and provide an alert for incorrect passwords.

## Hardware Components
- ESP32 Development Board
- SG90 Servo Motor
- Red LED
- Green LED
- Buzzer
- Resistors
- Jumper Wires
- 5V Power Supply

## Software Requirements
- Arduino IDE
- Android Studio
- Kotlin
- Bluetooth Low Energy (BLE)

## Working Principle
1. The user opens the Android application.
2. The application connects to the ESP32 using Bluetooth Low Energy.
3. The user enters the password.
4. If the password is correct, the ESP32 activates the green LED and unlocks the vehicle using the servo motor.
5. If the password is incorrect, the red LED and buzzer are activated.
6. The user can press the LOCK VEHICLE button to lock the system again.

## Features
- Android mobile application control
- Password-based authentication
- Bluetooth communication
- Automatic locking and unlocking
- LED status indication
- Buzzer alert for incorrect password

## Project Structure
- Vehicle-Access-Control-Android.zip – Android application source code
- ESP32_Vehicle_Access_Control.ino – ESP32 Arduino program

## Applications
- Vehicle access control
- Smart vehicle security prototypes
- IoT-based access control systems

## Developed Using
ESP32, Android Studio, Kotlin, Arduino IDE and Bluetooth Low Energy.

## Author
Electronics and Instrumentation Engineering Student
