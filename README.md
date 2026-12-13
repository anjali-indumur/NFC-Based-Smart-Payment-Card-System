# NFC-Based Smart Payment Card System

## 📌 Project Overview

The **NFC-Based Smart Payment Card System** is an RFID-based prototype developed using NodeMCU ESP8266 and the MFRC522 RFID reader module.

The system uses RFID cards to store and retrieve information. When a card is scanned, the system can read the stored data and connect to online services for Google Sheets data logging and Blynk email notifications.

This project demonstrates contactless card identification, data management, and IoT-based communication.

## 🎯 Project Objectives

- To develop an RFID-based contactless card system.
- To read and write information on compatible RFID cards.
- To connect the system to the internet using NodeMCU ESP8266.
- To send scanned card information to Google Sheets.
- To generate email notifications using the Blynk platform.

## 🛠️ Hardware Requirements

- NodeMCU ESP8266
- MFRC522 RFID Reader Module
- RFID Card / MIFARE 1K Tag
- Buzzer
- Jumper Wires
- USB Cable

## 💻 Software and Technologies Used

- Arduino IDE
- Embedded C/C++
- RFID Technology
- NodeMCU ESP8266
- MFRC522 Library
- Google Sheets
- Blynk IoT Platform
- SPI Communication
- Wi-Fi Connectivity

## ⚙️ Working Principle

1. The MFRC522 RFID reader detects a compatible RFID card.
2. The NodeMCU ESP8266 communicates with the RFID reader through SPI.
3. The system reads the card's unique identification number and stored information.
4. The project includes code to write and retrieve information from the RFID card.
5. Using Wi-Fi connectivity, the system can send card-related information to Google Sheets.
6. The Blynk integration can trigger an email notification when an RFID card is scanned.

## ✨ Key Features

- Contactless RFID card detection.
- Reading and writing data on RFID cards.
- Card identification using RFID technology.
- Google Sheets integration for data logging.
- Blynk-based email notifications.
- Wi-Fi connectivity through NodeMCU ESP8266.

## 📂 Project Structure

- `write_rfid_nodemcu/` – Code for writing and reading data on RFID cards.
- `send_data_to_google_sheet/` – Code for sending RFID data to Google Sheets.
- `sketch_final3.0/` – Code for RFID scanning and Blynk email notifications.
- `libraries/MFRC522/` – MFRC522 RFID library.

## 🚀 How to Run the Project

1. Install the Arduino IDE.
2. Install the ESP8266 board package.
3. Install the MFRC522 library.
4. Connect the MFRC522 reader to the NodeMCU ESP8266.
5. Open the required `.ino` file in Arduino IDE.
6. Configure your Wi-Fi credentials and required service settings.
7. Select the appropriate NodeMCU board and COM port.
8. Upload the code to the NodeMCU.
9. Scan a compatible RFID card and observe the output.

**Note:** Google Sheets and Blynk features require their respective service configurations. Keep Wi-Fi passwords, API tokens, and private URLs out of public source code.

## 🌍 Applications

- RFID-based identification systems.
- Contactless access and attendance prototypes.
- IoT-based card monitoring.
- Automated data logging systems.
- Smart card-based applications.

## 🔮 Future Enhancements

- Integration with a secure payment gateway.
- Improved authentication and data encryption.
- Real-time transaction monitoring.
- Mobile application integration.
- Enhanced user interface and reporting.

## 👩‍💻 Project Information

**Project:** NFC-Based Smart Payment Card System

**Domain:** Internet of Things (IoT) and Embedded Systems

**Controller:** NodeMCU ESP8266

**Technology:** RFID and Wi-Fi Communication

---

*This project is an academic prototype demonstrating RFID-based card operations and IoT integration. It does not independently process real financial transactions.*

