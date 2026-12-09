# Personal-Projects-Electronic-Safebox
Features the safebox's full code description, KiCad schematic, and PCB layout. 

//<img width="300" alt="Finished Mobile Robot Turtle" src="https://github.com/user-attachments/assets/b5dc2c1b-1ded-4c74-b9b6-ad6027468058" />

## Overview
This summer project aims to design and build an electronic safe box to store, conceal, and organise valuable assets. 

## Features
- Drives and turns in response to Logo commands sent over the serial interface
- Ultrasonic sensor detects obstructions greater than 0 cm and up to 30 cm away
- Active buzzer sounds whenever an obstruction is detected
- Custom PCB shield designed in KiCad to drive the two DC motors and connect the buzzer and ultrasonic sensor
- Enclosure features a battery holder to hold the battery pack, slots to insert the two motors, and snap-hooks to secure     the Arduino

## Hardware
- Board: Arduino Uno
- Actuators: SG90 Servo Motor
- Sensors: Contactless Scanner, 4 x 4 Matrix Keypad, SPST Rocker Switch (Arduino Connector), SPST Rocker Switch (12V Battery Pack) 
- Power: 8 × AA alkaline batteries (12 V pack)
- Display & Indicators - 16 x 2 LCD, Common Anode 7 Segment Display, Bi-Directional LED, Active Buzzer 

## Software
- Arduino C++, Arduino IDE 2.3.4
- Libraries: `Arduino.h`, `Servo.h`, 'Wire.h' & 'LiquidCrystal_I2C.h', 'Keypad.h', 'SPI.h', 'MFRC522.h'

## How to build and upload
1. Open the `.ino` file in Arduino IDE.
2. Install any libraries listed above.
3. Select your board and port, then click Upload.

## Author
Subath Heenkenda Mudiyanselage | [LinkedIn](https://www.linkedin.com/in/subath-heenkenda27/) | subath.heenkenda@outlook.com
