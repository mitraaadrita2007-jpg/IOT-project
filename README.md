# Smart Plant Monitoring System 🌱

## Overview
An IoT-based project that monitors plant health by measuring soil moisture, temperature, and humidity using an ESP32 microcontroller.

The collected sensor data is sent to the ThingSpeak cloud platform over Wi-Fi, where it can be monitored through graphs and visualizations.
flowchart TD

       ┌─────────┐
       │  Start  │
       └────┬────┘
            ↓
    ┌──────────────────┐
    │ Read Sensor Data │
    └────────┬─────────┘
             ↓
       ┌─────────┐
       │  ESP32  │
       └────┬────┘
            ↓
    ┌──────────────────┐
    │ Send Data via    │
    │ Wi-Fi            │
    └────────┬─────────┘
             ↓
    ┌──────────────────┐
    │ ThingSpeak       │
    │ Dashboard        │
    └──────────────────┘

## Components Used
- ESP32 Development Board
- Capacitive Soil Moisture Sensor
- DHT11 Temperature and Humidity Sensor

## Technologies Used
- C++ 
- Arduino Framework
- PlatformIO
- ThingSpeak IoT Cloud
- Wi-Fi

## Features
- Monitors soil moisture.
- Measures temperature and humidity.
- Sends sensor readings to ThingSpeak.
- Displays readings through cloud-based graphs.

## Current Progress
- [x] ESP32 project setup
- [x] Sensor library integration
- [x] Wi-Fi configuration
- [x] ThingSpeak integration
- [ ] Hardware connections
- [ ] Live sensor testing

## Future Improvements
- Add automatic watering recommendations.
- Develop a more detailed monitoring dashboard.
- Improve plant care recommendations.
