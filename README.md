# NOVA OS — ESP32 Handheld Firmware

Firmware for a small ESP32 handheld device: a 0.96" SSD1306 OLED screen, a push button and a piezo buzzer, with Bluetooth Low Energy connectivity, Wi-Fi weather fetching and a modular manager architecture.

## Features

- **BLE manager** — communicate with the device over Bluetooth Low Energy (`BLEManager`)
- **Display manager** — SSD1306 OLED rendering (`DisplayManager`)
- **Weather manager** — fetches weather data over Wi-Fi (`WeatherManager`)
- **Wi-Fi manager** — connection handling (`WiFiManager`)
- **Buzzer manager** — piezo feedback (`BuzzerManager`)

## Hardware

| Component | Connection |
|---|---|
| OLED SDA | GPIO 21 |
| OLED SCK (SCL) | GPIO 22 |
| OLED VDD | 3.3V / GND |
| Push button | GPIO 4 (active-LOW, internal pull-up) |
| Piezo buzzer | GPIO 16 |

Target board: **ESP32 DevKit** with a 128×64 SSD1306 OLED.

## System diagram

```mermaid
graph LR
    O["SSD1306 OLED<br/>SDA GPIO 21 / SCK GPIO 22"] --- D["DisplayManager"]
    B["Push button<br/>GPIO 4 (active-LOW)"] --- E["ESP32 DevKit<br/>NOVA OS firmware"]
    Z["Piezo buzzer<br/>GPIO 16"] --- BUZ["BuzzerManager"]
    D --- E
    BUZ --- E
    E <-->|"Bluetooth Low Energy"| P["Phone / BLE client"]
    E -->|"Wi-Fi"| W["Weather API"]
```

## Building

Open `NOVA_OS.ino` in the Arduino IDE (or any PlatformIO project pointing at this folder) with an ESP32 board package installed, select your board and upload.

## Project Layout

```
NOVA_OS/
├── NOVA_OS.ino        # Entry point and setup/loop
├── config.h           # Pins and settings
├── BLEManager.*       # Bluetooth Low Energy
├── DisplayManager.*   # OLED rendering
├── WeatherManager.*   # Wi-Fi weather fetch
├── WiFiManager.*      # Wi-Fi connection
└── BuzzerManager.*    # Piezo feedback
```

---

**About the author:** I'm Aarav, a 15-year-old developer, and this project is one of my self-taught experiments. Found a bug or have an idea? Open an issue — I'd love to hear it.