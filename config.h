#ifndef CONFIG_H
#define CONFIG_H

// =====================================================================
//  NOVA OS - Configuration Header
//  ESP32 + SSD1306 OLED Handheld Device
// =====================================================================
//
//  Wiring Guide:
//    ESP32         | SSD1306 OLED  | Button Module     | Buzzer
//    --------------|--------------|-------------------|--------
//    GPIO 21       | SDA          |                   |
//    GPIO 22       | SCK (SCL)    |                   |
//    3.3V          | VDD          | VCC               |
//    GND           | GND          | GND               | (-)
//    GPIO 4        |              | OUT               |
//    GPIO 16       |              |                   | (+)
//
//  Button module (VCC / OUT / GND) is active-LOW:
//    unpressed → OUT = HIGH,  pressed → OUT = LOW
//  The module has its own pull-up resistor.
//
//  Buzzer is a passive (square-wave) piezo element.
//    tone(pin, frequency) drives the positive leg.
//
//  OLED I2C Address: 0x3C (most common for 0.96" 128×64)
// =====================================================================

#include <Arduino.h>

// ---------------------------------------------------------------------
// Pin Definitions
// ---------------------------------------------------------------------
#define PIN_BUTTON       4
#define PIN_BUZZER       16
#define PIN_OLED_RST     -1       // -1 = share ESP32 reset

// I2C pins (default ESP32 I2C)
#define PIN_OLED_SDA     21
#define PIN_OLED_SCL     22

// ---------------------------------------------------------------------
// Display
// ---------------------------------------------------------------------
#define OLED_WIDTH       128
#define OLED_HEIGHT      64
#define OLED_ADDR        0x3C
#define I2C_SPEED        400000

// ---------------------------------------------------------------------
// Timing (ms)
// ---------------------------------------------------------------------
#define LONG_PRESS_MS    400
#define DEBOUNCE_MS      30
#define WEATHER_INTERVAL 900000UL   // 15 min
#define BOOT_STEP_MS     600
#define ANIM_INTERVAL    80

// ---------------------------------------------------------------------
// Network Credentials  ← EDIT THESE
// ---------------------------------------------------------------------
#define WIFI_SSID        "Home wifi 5G"
#define WIFI_PASS        "66251025"

// ---------------------------------------------------------------------
// Weather – Open-Meteo (free, no API key)
// ---------------------------------------------------------------------
#define WEATHER_LAT      "30.9133"
#define WEATHER_LON      "75.8665"
#define WEATHER_URL      "http://api.open-meteo.com/v1/forecast?latitude=" WEATHER_LAT "&longitude=" WEATHER_LON "&current_weather=true&hourly=temperature_2m,relative_humidity_2m,weathercode&timezone=auto"

// ---------------------------------------------------------------------
// System
// ---------------------------------------------------------------------
#define DEVICE_NAME      "NOVA"
#define FW_VERSION       "1.0.0"

// ---------------------------------------------------------------------
// Future Feature Switches
// ---------------------------------------------------------------------
// #define FEATURE_IR_REMOTE
// #define FEATURE_GAMES
// #define FEATURE_SENSORS
// #define FEATURE_TFT
// #define FEATURE_AI

#endif
