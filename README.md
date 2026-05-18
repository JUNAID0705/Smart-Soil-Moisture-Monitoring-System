# Smart Soil Moisture Monitoring System

## Overview
The Smart Soil Moisture Monitoring System is an Arduino Nano based embedded project designed to monitor soil moisture, temperature, humidity, and real-time clock data. The system displays all sensor readings on a 16x2 I2C LCD for real-time environmental monitoring.

This project is suitable for smart agriculture, greenhouse monitoring, and automated irrigation applications.

---

## Features
- Real-time soil moisture monitoring
- Temperature and humidity measurement using BME680
- Real-time clock display using DS3231 RTC
- 16x2 I2C LCD output display
- Moisture percentage calculation with calibration support
- Simple and lightweight Arduino IDE code

---

## Components Used
- Arduino Nano
- Capacitive Soil Moisture Sensor V1.2
- BME680 Environmental Sensor
- DS3231 RTC Module
- 16x2 LCD with I2C Module
- Jumper Wires
- Breadboard

---

## Libraries Required
Install the following libraries from the Arduino IDE Library Manager:

- Wire
- LiquidCrystal_I2C
- Adafruit Sensor
- Adafruit BME680
- RTClib

---

## Working Principle
The system continuously reads:
- Soil moisture data from the capacitive moisture sensor
- Temperature and humidity data from the BME680 sensor
- Current time from the DS3231 RTC module

The Arduino Nano processes the sensor values and displays:
- Current time
- Soil moisture percentage
- Temperature
- Humidity

on the 16x2 I2C LCD.

---

## Soil Moisture Calibration
The project uses calibration values to improve moisture accuracy.

```cpp
const int dryValue = 600;
const int wetValue = 250;
