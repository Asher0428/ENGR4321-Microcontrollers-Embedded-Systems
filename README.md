# [Project name : ESP32 Ultrasonic Distance Display System]

Course: ENGR 4321 Microcontroller and Embedded Systems  
Student: Taejoo Kim  
Date: 02/06/2026  

## Project Overview
This project measures the distance to an object using an HC-SR04 ultrasonic sensor and displays the measured value on a 16×2 LCD screen. 
The ESP32 microcontroller processes the sensor signal and continuously updates the distance reading in centimeters in real time.

## Hardware Components (Simulated)
Microcontroller: ESP32 DevKit V1  
Input: HC-SR04 Ultrasonic Distance Sensor  
Output: 16×2 LCD Display (HD44780, 4-bit mode)

## Simulation Link
[Click here to view the Wokwi Simulation](https://wokwi.com/projects/455248721362668545)

## How it works 
The ESP32 sends a trigger signal to the HC-SR04 ultrasonic sensor and measures the echo return time. 
The time delay is converted into distance in centimeters using the speed of sound equation. 
The calculated distance is displayed on the LCD screen and updated every 200 milliseconds. 
If no object is detected within range, the LCD shows "Out of range."
