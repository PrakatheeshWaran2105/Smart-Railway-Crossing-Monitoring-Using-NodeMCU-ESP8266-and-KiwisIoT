 
# Smart Railway Crossing Monitoring Using NodeMCU ESP8266 and KiwisIoT

## Introduction

The Smart Railway Crossing Monitoring System is an IoT-based project designed to automate railway crossing barrier operations using a NodeMCU ESP8266. It uses two IR obstacle sensors to detect train movement, an SG90 servo motor to control the railway barrier, LEDs to indicate crossing status, and an active buzzer to provide an alert.

The system sends real-time railway crossing information to the KiwisIoT cloud platform, allowing users to monitor train detection and barrier status through an IoT dashboard.

## Project Overview

This project demonstrates an automated railway crossing model that detects an approaching train and controls the barrier accordingly.

When the first IR sensor detects a train, the system closes the barrier, turns ON the red LED, turns OFF the green LED, and activates the buzzer.

When the train reaches the second IR sensor and both sensors become clear, the system opens the barrier and restores the normal crossing indication.

The NodeMCU ESP8266 also sends crossing information to the KiwisIoT platform.

## Features

- Automatic railway barrier control.
- Train detection using two IR sensors.
- Servo motor-based barrier movement.
- Red LED indication when the barrier is closed.
- Green LED indication when the barrier is open.
- Buzzer alert during train movement.
- Real-time IoT monitoring using KiwisIoT.
- Serial Monitor status updates.

## Hardware Components

| Component | Quantity |
|---|---:|
| NodeMCU ESP8266 | 1 |
| IR Obstacle Sensors | 2 |
| SG90 Servo Motor | 1 |
| Red LED | 1 |
| Green LED | 1 |
| Active Buzzer | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |

**Note:** Use current-limiting resistors with bare LEDs. A suitable power arrangement may be required for the servo motor.

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- ESP8266Servo Library
- Compatible KiwisIoT Library
- KiwisIoT Cloud Platform

## Circuit Connections

| Component | Pin | NodeMCU ESP8266 |
|---|---|---|
| IR Sensor 1 | OUT | D1 |
| IR Sensor 1 | VCC | 3V3 |
| IR Sensor 1 | GND | GND |
| IR Sensor 2 | OUT | D2 |
| IR Sensor 2 | VCC | 3V3 |
| IR Sensor 2 | GND | GND |
| Servo Motor | Signal | D5 |
| Servo Motor | VCC | VIN |
| Servo Motor | GND | GND |
| Red LED | Anode (+) | D6 through resistor |
| Red LED | Cathode (-) | GND |
| Green LED | Anode (+) | D7 through resistor |
| Green LED | Cathode (-) | GND |
| Active Buzzer | Positive (+) | D0* |
| Active Buzzer | Negative (-) | GND |

*Use a suitable driver if the buzzer current exceeds the safe GPIO output limit. Servo power must be adequate and its ground connected to NodeMCU ground.*

## Working Principle

1. The first IR sensor detects the approaching train.
2. The NodeMCU receives the detection signal.
3. The SG90 servo motor closes the railway barrier.
4. The red LED turns ON and the green LED turns OFF.
5. The active buzzer produces an alert.
6. The second IR sensor detects the train passing the crossing.
7. After both sensors become clear, the NodeMCU opens the barrier.
8. The green LED turns ON and the buzzer turns OFF.
9. Crossing and train detection information is sent to the KiwisIoT dashboard.

## KiwisIoT Cloud Monitoring

The system sends four data values to the KiwisIoT platform.

| Channel | Parameter | Description |
|---|---|---|
| 0 | Train Detection | 0 = No Train, 1 = Train Detected |
| 1 | Crossing Status | 0 = Open, 1 = Closed |
| 2 | Barrier Status | 0 = Open, 1 = Closed |
| 3 | Warning Status | 0 = Normal, 1 = Warning |

## Applications

- Educational railway crossing automation models.
- IoT-based transportation monitoring demonstrations.
- Embedded systems and automation learning.
- Smart transportation project demonstrations.
- Sensor-based barrier control prototypes.

## Advantages

- Reduces the need for manual barrier operation in the demonstration model.
- Provides visual and audio alerts.
- Supports remote monitoring through an IoT dashboard.
- Demonstrates sensor-based automation using an ESP8266.
- Combines embedded systems and cloud monitoring.

## Limitations and Safety

This project is an educational prototype. It is not designed, certified, or suitable for controlling real railway crossings. Actual railway safety systems require certified fail-safe hardware, redundant train detection, communication systems, and professional engineering validation.

The prototype also depends on correct IR sensor alignment and reliable power for the servo motor.

## Conclusion

The Smart Railway Crossing Monitoring System demonstrates how IoT and automation can be combined to monitor train movement and control a miniature railway barrier. Using NodeMCU ESP8266, IR sensors, a servo motor, LEDs, a buzzer, and KiwisIoT, the project provides an educational example of automated transportation monitoring.

Project Link:https://www.hackster.io/prakatheesh2105/iot-based-railway-crossing-monitoring-esp8266-kiwisiot-840146
## Web Links

- **KiwisIoT Platform:** https://kiwisiot.in/
- **KiwisIoT Projects:** https://github.com/Kiwistron/KiwisIoT-Projects
