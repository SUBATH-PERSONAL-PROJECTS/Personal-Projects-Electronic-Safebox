# Personal-Projects-Electronic-Safebox
Features the safebox's full code description, KiCad schematic, and PCB layout. 



<img width="426" height="278" alt="image" src="https://github.com/user-attachments/assets/87cf71ed-5890-44d2-9623-75f3ae369a8b" />




## Overview
This summer project aims to design and build an electronic safe box to store, conceal, and organise valuable assets. 

## Features
- Two analogue pins are configured as digital outputs to control a bidirectional switch. It emits a green light whenever a correct PIN is entered from the keypad or when the keycard is scanned on the contactless scanner. If the PIN is incorrect, the LED emits red light.
- A buzzer module is used to alert the user
- Features op-amp circuitry configured as a comparator to activate the buzzer module whenever an incorrect PIN is entered. The buzzer module interfaces with the bidirectional LED.
- Features a 5-second timer to allow the system and servo to cool down after activation. A 74LS47N initialises the value 5 in binary and drives the 7-segment display's segments. The program initialises and decrements the count by one second. 
- A 16 x 2 LCD displays the pin and indicates to the user whether the activation was successful or in successful.
- A 4×4 matrix keypad is used to map and read the keys 1, 2, A, B, E (Enter), and R (Reset) as inputs.
- An SG90 servo acts as an actuator to open the safe by rotating 180 degrees. The lid is screwed directly onto the servo.
- A linear voltage regulator (LVR) is used to regulate the 12V input from the battery pack to power the SG90 servo.
- A contactless scanner detects a key module or keycard to activate the safe box. 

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
