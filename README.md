# Real-Time Water Level Monitoring

ESP32 project that measures the water level in a tank with an ultrasonic sensor, shows it on LEDs and sounds a buzzer when the tank is almost full. Designed for the Wokwi simulator.

## Components

- ESP32 DevKit C
- HC-SR04 ultrasonic sensor
- 5 LEDs with 220 Ω resistors
- Buzzer

## Connections

| Component | ESP32 pin |
|---|---|
| HC-SR04 TRIG | GPIO 5 |
| HC-SR04 ECHO | GPIO 18 |
| HC-SR04 VCC / GND | 5V / GND |
| LEDs 1 to 5 | GPIO 13, 14, 27, 26, 25 |
| Buzzer | GPIO 33 and GND |

## How it works

The sensor measures the distance to the water surface. A distance of 100 cm is treated as empty (0%) and 5 cm as full (100%).

LEDs blink one by one up to the current level. They join at 1%, 25%, 50%, 70% and 90%.

The buzzer runs in a separate FreeRTOS task. It starts beeping at 90% and stops when the level drops below 85%. The level is also printed to the Serial Monitor at 115200 baud.

## Run in Wokwi

1. Create a new ESP32 project on [wokwi.com](https://wokwi.com).
2. Replace `sketch.ino` and `diagram.json` with the files from this repository.
3. Start the simulation.
4. Click the ultrasonic sensor and change the distance to change the water level.

## Real hardware note

The HC-SR04 ECHO pin outputs 5 V. Use a voltage divider (for example 1 kΩ and 2 kΩ) before GPIO 18.
