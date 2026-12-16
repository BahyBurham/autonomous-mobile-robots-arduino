# Autonomous Mobile Robots & Mechatronic Sensor Systems (`Arduino` / `C++`)

![Platform](https://img.shields.io/badge/Platform-Arduino_Embedded_C%2B%2B-00979D?style=flat-square&logo=arduino)
![Sensors](https://img.shields.io/badge/Sensors-Ultrasonic_HC--SR04_%7C_Dual_IR_%7C_SS41F_Hall_Effect-F59E0B?style=flat-square)
![Actuators](https://img.shields.io/badge/Actuators-L298N_H--Bridge_%7C_4WD_AFMotor_%7C_Servo-10B981?style=flat-square)

> **Author:** Bahy Burham — *Mechatronics Engineering, Sakarya University of Applied Sciences (SUBÜ)*

---

## Overview

A collection of hands-on **autonomous mobile robotics** and **mechatronic sensor instrumentation** systems built on the Arduino platform, demonstrating multi-sensor reactive navigation, 4WD optical/ultrasonic human-target tracking, hardware PWM timer conflict resolution, and bipolar magnetic Hall-effect sensing.

---

## 1. 4WD Autonomous Human-Following Mobile Robot ([`human_following_robot.ino`](./human_following_robot/human_following_robot.ino))

A 4-wheel-drive autonomous mobile robot engineered to lock onto and follow a moving human operator or lead vehicle using combined **ultrasonic distance windowing (`HC-SR04`)** and **dual optical infrared (`IR`) lateral tracking sensors**.

| 4WD Mobile Robot Platform (Isometric) | Sensor Turret & Chassis (Front View) |
| :---: | :---: |
| <img src="./assets/human_following_robot_iso.png" alt="4WD Human Following Robot Isometric" width="420" /> | <img src="./assets/human_following_robot_front.png" alt="4WD Human Following Robot Front" width="420" /> |

### Complete Hardware Wiring Schematic
<p align="center">
  <img src="./assets/human_following_fritzing_wiring.png" alt="4WD Human Following Robot Circuit Wiring Diagram" width="88%" />
</p>

- **Actuation:** Quad DC gearmotors driven via 4-channel motor shield (`AF_DCMotor` @ `1 kHz` PWM) with differential skid-steering (`200 / 100` outer/inner wheel speed differential).
- **Tracking State Machine:** Executes a `0°–160°` servo initialization scan at boot, tracks targets inside a `10–30 cm` longitudinal window, pivots left/right on lateral IR detection, holds position in the `6–10 cm` neutral safety buffer, and automatically reverses if the target approaches closer than `< 6 cm`.

---

## 2. Multi-Sensor Obstacle-Avoidance Robot with Custom Timer-Safe Servo Driver ([`obstacle_avoidance_robot.ino`](./obstacle_avoidance_robot/obstacle_avoidance_robot.ino))

- **Sensor Fusion:** Front `HC-SR04` ultrasonic time-of-flight rangefinder (`25 cm` emergency stop threshold with `12 ms` non-blocking timeout protection) paired with left/right lateral `IR` obstacle sensors (`Pin 10`, `Pin 4`).
- **Timer1 PWM Conflict Fix:** Standard Arduino `Servo.h` takes over hardware `Timer1`, disabling `analogWrite()` PWM motor speed control on `Pin 9` (`enA`). To preserve dual-channel `L298N` H-Bridge PWM speed regulation (`Pin 9` & `Pin 3`), a **custom microsecond pulse-width servo driver (`moveServo`, `500–2500 µs` on `Pin 2`)** was written from scratch.

---

## 3. Bipolar Digital Hall-Effect Magnetic Sensor Instrumentation ([`hall_effect_sensor.ino`](./hall_effect_sensor_lab/hall_effect_sensor.ino))

Experimental characterization and microcontroller interfacing of `KY-003 / SS41F` bipolar digital Hall-effect magnetic field sensors (`4.5–24 VDC`) used in contactless rotary encoders, brushless motor commutation, and proximity switches.

| Magnetic Hall-Effect Hardware Setup 1 | Magnetic Hall-Effect Hardware Setup 2 |
| :---: | :---: |
| <img src="./hall_effect_sensor_lab/images/setup_1.png" alt="Hall Effect Sensor Lab 1" width="420" /> | <img src="./hall_effect_sensor_lab/images/setup_2.png" alt="Hall Effect Sensor Lab 2" width="420" /> |

---

## Repository Structure

```text
autonomous-mobile-robots-arduino/
├── human_following_robot/
│   └── human_following_robot.ino      # 4WD ultrasonic + dual-IR target-tracking firmware
├── obstacle_avoidance_robot/
│   └── obstacle_avoidance_robot.ino   # L298N + Ultrasonic + Dual-IR + custom timer-safe servo driver
├── hall_effect_sensor_lab/
│   ├── hall_effect_sensor.ino         # KY-003 / SS41F magnetic field sensing firmware
│   └── images/                        # Experimental hardware lab captures
├── assets/                            # 4WD robot hardware photos & full Fritzing wiring schematic
└── README.md
```
