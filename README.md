# IoT WiFi Scanning Project

An embedded C++ firmware project built with PlatformIO that scans nearby WiFi networks and accepts user input for configuration or interaction.

## Overview

This project runs on a microcontroller (e.g., ESP32/ESP8266) and performs WiFi network scanning, capturing available access points and their details. It also supports user input, allowing interaction with the device to configure or trigger scanning behavior.

## Features

- **WiFi Scanning** — Detects and lists nearby WiFi networks (SSID, signal strength, etc.).
- **User Input Handling** — Accepts input to control or configure scanning behavior.
- **PlatformIO-based** — Structured for easy building, testing, and flashing to embedded hardware.

## Tech Stack

| Component     | Technology     |
|---------------|----------------|
| Language      | C++            |
| Build System  | PlatformIO     |
| Target        | Microcontroller (ESP32/ESP8266-class device) |

## Project Structure

IOT-PROJECT-WIFI-SCANING/
├── include/       (Header files)
├── lib/           (Project-specific libraries)
├── src/           (Main firmware source code)
├── test/          (Unit tests)
├── .vscode/       (Editor configuration)
├── platformio.ini (PlatformIO project configuration)
└── .gitignore

## Getting Started

### Prerequisites

- PlatformIO Core or the PlatformIO IDE extension (VS Code)
- A compatible microcontroller board (e.g., ESP32/ESP8266)
- USB cable for flashing

### Setup & Build

git clone https://github.com/marymachariam/IOT-PROJECT-WIFI-SCANING.git
cd IOT-PROJECT-WIFI-SCANING
pio run

### Upload to Device

pio run --target upload

### Monitor Serial Output

pio device monitor

## Configuration

Update platformio.ini with your board type and serial port settings before building and uploading.

## Roadmap

- [ ] Add support for saving scan results
- [ ] Web-based or app-based interface for scan results
- [ ] Support for additional board types


## Author

**Mary Macharia**
