# Soldier Health & Position Tracking System

An embedded IoT prototype for monitoring soldier health parameters and tracking location in near real time. The system combines physiological sensors, GPS positioning, an ATmega328-based controller, and GSM communication to send health and location information.

## Project Overview

The project is designed as a field-monitoring concept where sensor readings are collected by a microcontroller, processed locally, and communicated remotely through GSM. GPS coordinates provide the soldier's location along with the monitored health information.

## Key Features

- 🌡️ Temperature monitoring using an LM35 sensor
- ❤️ Heartbeat monitoring using a heartbeat sensor
- 📍 GPS-based latitude and longitude tracking
- 📡 GSM communication for remote SMS alerts
- 🖥️ 16×2 LCD for local status display
- 🔔 Buzzer and LED indicators for alerts
- 🔌 Embedded hardware and circuit integration

## Hardware Components

| Component | Purpose |
|---|---|
| ATmega328 | Main microcontroller |
| SIM800/SIM808 | GSM communication |
| GPS module | Location tracking |
| LM35 | Temperature sensing |
| Heartbeat sensor | Heart-rate sensing |
| 16×2 LCD | Local display |
| MAX232 | Serial communication interface |
| Buzzer / LED | Status and alert indication |

## System Workflow

```text
Health Sensors + GPS
        ↓
     ATmega328
        ↓
Data Processing & Status Check
        ↓
   LCD / Alert Output
        ↓
   GSM SMS Communication
        ↓
Remote Health + Location Update
```

## Repository Contents

- `CODE/` — Embedded source code and programs
- `Datasheets/` — Component datasheets and reference material
- `Presentation/` — Project presentation material
- `Report/` — Project report and documentation
- `circuit diagrams/` — Circuit and wiring diagrams
- `LICENSE` — Project license

> Folder names above reflect the current repository structure.

## Applications

- Soldier health and position monitoring
- Emergency response and remote alert systems
- Remote IoT-based health monitoring
- Location-aware safety and rescue systems

## Skills Demonstrated

`Embedded C` · `Microcontrollers` · `IoT` · `GPS` · `GSM` · `Sensor Integration` · `Serial Communication` · `Electronics` · `Embedded Systems`

## Project Documentation

Supporting design, datasheet, presentation, and report files are organized in the repository folders for reference and review.

## Author

**Rohith**

GitHub: [Crohith123](https://github.com/Crohith123)
