# RFID-Based Smart Attendance System 📇

## Project Overview
The RFID-Based Smart Attendance System is an Arduino-based project designed to identify registered students using RFID cards and record attendance electronically.

The system uses an MFRC522 RFID reader, Arduino Uno and a 16×2 I2C LCD display.

## Features
- RFID-based student identification.
- Automatic attendance recording.
- Student name display on LCD.
- Unknown card detection.
- Duplicate attendance prevention during the current session.
- Serial communication for spreadsheet logging.

## Hardware Components
- Arduino Uno
- MFRC522 RFID Reader
- RFID Cards and Tags
- 16×2 I2C LCD
- Breadboard
- Jumper Wires

## Software Requirements
- Arduino IDE
- MFRC522 Library
- LiquidCrystal_I2C Library
- SPI and Wire Libraries
- Compatible Excel serial logging software

## Working Principle
1. The RFID reader scans a student's card.
2. Arduino reads the unique card ID.
3. The ID is compared with registered student records.
4. The student's name is displayed on the LCD.
5. Attendance information is transmitted to the computer for spreadsheet logging.

## Repository Structure
- `src/` – Arduino source code
- `images/` – Project photographs
- `circuit/` – Circuit diagram
- `documentation/` – Project report

## Developer
**Nagul**

B.E. VLSI  
KPR Institute of Engineering and Technology

## Project Status
Reconstructed source code and documentation. Hardware testing is pending.
