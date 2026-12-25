# Multi-Axis Robotic Arm

An Arduino-based 4-DOF robotic arm developed from scratch, implementing **Forward and Inverse Kinematics** for direct joint control and Cartesian XYZ positioning.

🥈 **2nd Place — Arduino Robotic Training (ART), 9th Edition**, organized by Wameedh Scientific Club at IGEE EX-INELEC.

---

## Project Overview

The robotic arm supports two independent control modes:

- **Forward Kinematics:** Direct joint-angle control through a Bluetooth mobile application.
- **Inverse Kinematics:** Cartesian positioning by entering target XYZ coordinates.

---

## Features

### 1. Forward Kinematics — Bluetooth Control

- Control the base, shoulder, elbow, and gripper.
- Receive commands wirelessly through the HC-05 Bluetooth module.
- Use a mobile application for continuous joint control.
- Control movement through predefined commands.

**Source:** `Forward_Kinematics.ino`

### 2. Inverse Kinematics — Cartesian Control

- Enter target XYZ coordinates.
- Calculate joint angles using geometric inverse kinematics.
- Convert Cartesian positions into servo movements.
- Use the Ramp library for smooth motion control.
- Handle unreachable target positions.

**Source:** `Inverse_kinematics.ino`

---

## Hardware Components

| Component | Specification |
|---|---|
| Microcontroller | ATmega328P of Arduino Uno R3 |
| Base Servo | MG996R |
| Shoulder Servo | MG996R |
| Elbow Servo | MG996R |
| Gripper Servo | SG90 |
| Bluetooth Module | HC-05 |
| Power Supply | External power supply for servos |

---

## Kinematic Parameters

| Parameter | Value |
|---|---:|
| L1 | 11.8 cm |
| L2 | 23 cm |
| Y0 | 13.5 cm |
| X0 | 0 |
| Z0 | 0 |

---

## Wiring & Pin Configuration

### Servo Connections

| Servo | Arduino Pin |
|---|---:|
| Base | 6 |
| Shoulder | 9 |
| Elbow | 5 |
| Gripper | 11 |

### Bluetooth Connections

The HC-05 communicates with the Arduino by UART through SoftwareSerial.

| HC-05 | Arduino Uno |
|---|---|
| TX | Pin 12 (RX) |
| RX | Pin 13 (TX) |
| VCC | 5V |
| GND | GND |

**Important:** Check the HC-05 RX voltage compatibility and use a voltage divider to protect it .

---

## Software Architecture

### Forward Kinematics

```text
Mobile Application
        |
        v
   HC-05 Bluetooth
        |
        v
  SoftwareSerial
        |
        v
    Arduino Uno
        |
        v
   Servo Control
        |
        v
    Robotic Arm
```

### Inverse Kinematics

```text
   XYZ Coordinates
         |
         v
  Geometric IK Solver
         |
         v
   Joint Angle Calculation
         |
         v
    Ramp Motion Control
         |
         v
      Servo Motors
```

---

## Libraries & Dependencies

| Library | Purpose |
|---|---|
| Servo.h | Servo motor control |
| SoftwareSerial.h | Bluetooth serial communication |
| Ramp.h | Smooth motion and ramp control |
| math.h | Mathematical calculations |

---

## How to Run

1. Clone or download the repository.
2. Install the required libraries.
3. Open the desired `.ino` file in Arduino IDE.
4. Connect the hardware according to the pin configuration.
5. Select Arduino Uno and the correct COM port.
6. Upload the corresponding sketch.

**Forward Kinematics:**
- Connect the mobile application to the HC-05.
- Send commands to control the robotic arm.

**Inverse Kinematics:**
- Open the Serial Monitor.
- Enter the target XYZ coordinates.
- Observe the calculated movements.

---

## Project Documentation

The competition PDF contains project photographs and documentation.

📄 [ART V9.0 Competition — Project PDF](ART%20V9.0%20Competition.pdf)

---

## Repository Structure

```text
Industrial-Robotic-Arm-ART-V09-/
│
├── Forward_Kinematics.ino
├── Inverse_kinematics.ino
├── ART V9.0 Competition.pdf
└── README.md
```

---

## Team

- Bali Alaa
- Said El Fiad
- Ikram Rebatchi
- Hamza Bouhrama

**Supervisor:** Lounis Belounis

---

*Arduino Robotic Training (ART), 9th Edition — Wameedh Scientific Club, IGEE EX-INELEC.*
