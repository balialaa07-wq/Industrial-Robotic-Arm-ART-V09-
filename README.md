# Multi-Axis Robotic Arm

A multi-axis robotic arm built from scratch with Arduino. It uses forward and inverse kinematics to turn 3D coordinates into precise joint movements.

🥈 2nd place at the Arduino Robotic Training (ART) 9th Edition, hosted by Wameedh Scientific Club at IGEE EX-INELEC.

## Features
### 1. Forward kinematics (Bluetooth control)
- Control each joint angle from a mobile app.
- Uses a Bluetooth module to receive commands.
- File: forward_kinematics.ino

### 2. Inverse kinematics (Serial Monitor control)
- Type the target 3D coordinates (x, y, z) in the Serial Monitor.
- The Arduino calculates the joint angles and moves the arm.
- File: inverse_kinematics.ino

## Hardware
- Arduino Uno board
- Servo Motors : 3 Mg996r , 1 Sg90 
- HC-05 Bluetooth Module 
- Power Supply 

## How to run
1. Open the .ino file you want in Arduino IDE.
2. Connect the hardware.
3. Upload the code.
4. Forward: connect the app to the Bluetooth module and move the joints.
5. Inverse: open the Serial Monitor and enter the coordinates.

## Team
- Bali Alaa
- Said El Fiad
- Ikram Rebatchi
- Hamza Bouhrama

Supervised by Lounis Belounis.
