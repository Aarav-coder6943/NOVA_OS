// ===================================================================
//   NOVA OS  –  ESP32 Handheld Firmware
//   Author :  NOVA
//   Device :  ESP32 DevKit  +  0.96" SSD1306 OLED (128×64)
//            + 1× push button  +  1× piezo buzzer
//
//   Wiring:
//     OLED SDA  → GPIO 21      OLED SCK (SCL)  → GPIO 22
//     OLED VDD  → 3.3V         OLED GND        → GND
//     BTN VCC   → 3.3V         BTN OUT         → GPIO 4
//     BTN GND   → GND          (active-LOW module with built-in pull-up)
//     BUZZER (+) → GPIO 16     BUZZER (-)      → GND
//
//   Required Libraries (Arduino IDE Library Manager):
//     - Adafruit GFX                by Adafruit
//     - Adafruit SSD1306            by Adafruit
//     - ArduinoJson                 by Benoit Blanchon
//     - (WiFi, HTTPClient built-in with ESP32 core)
//
//   Features:
//     • Boot animation + self-test
//     • 5‑item icon menu
//     • Phone Companion (BLE skeleton)
//     • Laptop Companion (Wi‑Fi data placeholder)
//     • Wi‑Fi status page
//     • Weather via Open-Meteo API (free)
//     • Settings (brightness, sound, about)
//     • Non‑blocking button with short/long press
//     • Buzzer tones (startup, click, success)
// ===================================================================

#include "config.h"
#include "BuzzerManager.h"
#include "DisplayManager.h"
#include "WiFiManager.h"
#include "BLEManager.h"
#include "WeatherManager.h"

// ----------------------------------------------------------------
//  Forward declarations
// ----------------------------------------------------------------
void handleShortPress();
void handleLongPress();
void updateAnimFrame();
void drawCurrentScreen();

// ----------------------------------------------------------------
//  State machine
// ----------------------------------------------------------------
enum AppState : uint8_t {
  ST_BOOT,
  ST_HOME,
  ST_MENU,
  ST_PHONE,
  ST_LAPTOP,
  ST_WIFI,
  ST_WEATHER,
  ST_SETTINGS,
  ST_SETTINGS_BRIGHTNESS,
  ST_SETTINGS_SOUND,
  ST_SETTINGS_ABOUT
} _state = ST_BOOT;

// ----------------------------------------------------------------
//  Global instances
// ----------------------------------------------------------------
BuzzerManager   buzzer(PIN_BUZZER);
DisplayManager  display;
WiFiManager     wifiMgr;
BLEManager      bleMgr;
WeatherManager  weatherMgr;

// ----------------------------------------------------------------
//  Menu definitions
// ----------------------------------------------------------------
static const char* menuItems[] = {
  "Phone Companion",
  "Laptop Companion",
  "Wi-Fi",
  "Weather",
  "Settings"
};
static constexpr uint8_t MENU_COUNT = sizeof(menuItems) / sizeof(menuItems[0]);

static const char* settingsItems[] = {
  "Brightness",
  "Sound",
  "About NOVA"
};
static constexpr uint8_t SETTINGS_COUNT = sizeof(settingsItems) / sizeof(settingsItems[0]);

// ----------------------------------------------------------------
//  State variables
// ----------------------------------------------------------------
static uint8_t      menuSel       = 0;            // current menu selection
static uint8_t      settingsSel   = 0;            // settings sub‑selection
static unsigned long animFrame    = 0;            // global animation counter
static unsigned long lastAnim     = 0;

// Boot sequence
static uint8_t      bootStep      = 0;
static unsigned long bootTimer    = 0;

// Button
static int          btnLast       = HIGH;
static unsigned long btnDownMs   = 0;
static bool         btnHandled   = false;

// Placeholder data for laptop companion (would be received over Wi‑Fi)
static float        laptopCPU     = 0, laptopRAM = 0, laptopGPU = 0;
static bool         laptopConnected = false;

// ===================================================================
//  Arduino entry points
// ===================================================================

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println(F("\n--- NOVA OS boot ---"));

  // ---- Hardware init ----
  pinMode(PIN_BUTTON, INPUT);   // button module has its own pull-up

  buzzer.begin();
  if (!display.begin()) {
    Serial.println(F("OLED init failed!"));
    while (1) delay(100);
  }
  Serial.println(F("OLED OK"));

  // Start BLE advertising
  bleMgr.begin(DEVICE_NAME);

  // Start Wi‑Fi (non‑blocking)
  wifiMgr.connect();

  // Boot screen (blocking sequential – fine for init)
  display.drawBoot(0);  buzzer.playClick();  delay(BOOT_STEP_MS);
  display.drawBoot(1);  buzzer.playClick();  delay(BOOT_STEP_MS);
  display.drawBoot(2);  buzzer.playClick();  delay(BOOT_STEP_MS);
  display.drawBoot(3);  buzzer.playClick();  delay(600);
  buzzer.playStartup();

  display.drawBoot(4);  // "Ready"
  delay(800);

  _state = ST_HOME;
}

void loop() {
  // ---- Always-running housekeeping ----
  buzzer.tick();
  wifiMgr.tick();
  bleMgr.tick();
  weatherMgr.tick();
  updateAnimFrame();

  // ---- Button handling (non‑blocking) ----
  int btn = digitalRead(PIN_BUTTON);
  if (btn == LOW && btnLast == HIGH) {         // press started
    btnDownMs = millis();
    btnHandled = false;
  }
  if (btn == HIGH && btnLast == LOW) {         // released
    unsigned long dur = millis() - btnDownMs;
    if (!btnHandled) {
      if (dur < LONG_PRESS_MS) handleShortPress();
      else                     handleLongPress();
    }
  }
  btnLast = btn;

  // Long-press detection while still held
  if (btn == LOW && !btnHandled && (millis() - btnDownMs >= LONG_PRESS_MS)) {
    btnHandled = true;
    handleLongPress();
  }

  // ---- Draw ----
  drawCurrentScreen();

  // ---- Future expansion hooks ----
  // #ifdef FEATURE_IR_REMOTE     irRemoteTick();
  // #ifdef FEATURE_GAMES          gamesTick();
  // #ifdef FEATURE_SENSORS        sensorsTick();
  // #ifdef FEATURE_AI             aiTick();
}

// ===================================================================
//  Button callbacks
// ===================================================================

void handleShortPress() {
  buzzer.playClick();

  switch (_state) {
    case ST_HOME:
      _state = ST_MENU;
      menuSel = 0;
      break;

    case ST_MENU:
      menuSel = (menuSel + 1) % MENU_COUNT;
      break;

    case ST_SETTINGS:
      settingsSel = (settingsSel + 1) % SETTINGS_COUNT;
      break;

    case ST_SETTINGS_BRIGHTNESS:
      display.setContrast(constrain(display.contrast() + 30, 0, 255));
      break;

    case ST_SETTINGS_SOUND:
      buzzer.setEnabled(!buzzer.isEnabled());
      break;

    default:
      // Inside an app → next page / toggle placeholder
      break;
  }
}

void handleLongPress() {
  buzzer.playSuccess();

  switch (_state) {
    case ST_HOME:
      _state = ST_MENU;
      menuSel = 0;
      break;

    case ST_MENU:
      switch (menuSel) {
        case 0:  _state = ST_PHONE;   break;
        case 1:  _state = ST_LAPTOP;  break;
        case 2:  _state = ST_WIFI;    break;
        case 3:  _state = ST_WEATHER;
                 weatherMgr.request(); break;
        case 4:  _state = ST_SETTINGS;
                 settingsSel = 0;      break;
      }
      break;

    // Settings menu
    case ST_SETTINGS:
      switch (settingsSel) {
        case 0:  _state = ST_SETTINGS_BRIGHTNESS; break;
        case 1:  _state = ST_SETTINGS_SOUND;      break;
        case 2:  _state = ST_SETTINGS_ABOUT;      break;
      }
      break;

    // Sub-settings → back to settings menu
    case ST_SETTINGS_BRIGHTNESS:
    case ST_SETTINGS_SOUND:
    case ST_SETTINGS_ABOUT:
      _state = ST_SETTINGS;
      settingsSel = 0;
      break;

    // Any app → back to Home
    default:
      _state = ST_HOME;
      break;
  }
}

// ===================================================================
//  Screen drawing
// ===================================================================

void drawCurrentScreen() {
  switch (_state) {

    case ST_HOME:
      display.drawHome(
        wifiMgr.isConnected(),
        bleMgr.isConnected(),
        weatherMgr.temperature(),
        weatherMgr.isReady()
      );
      break;

    case ST_MENU:
      display.drawMenu(menuItems, MENU_COUNT, menuSel, animFrame);
      break;

    case ST_PHONE:
      display.drawPhone(
        bleMgr.isConnected(),
        bleMgr.phoneName(),
        bleMgr.phoneBattery()
      );
      break;

    case ST_LAPTOP:
      display.drawLaptop(laptopConnected, laptopCPU, laptopRAM, laptopGPU);
      break;

    case ST_WIFI:
      display.drawWiFi(
        wifiMgr.isConnected() ? wifiMgr.getSSID().c_str() : nullptr,
        wifiMgr.getRSSI(),
        wifiMgr.getIP()
      );
      break;

    case ST_WEATHER:
      display.drawWeather(
        weatherMgr.temperature(),
        weatherMgr.condition(),
        weatherMgr.humidity(),
        weatherMgr.isFetching(),
        animFrame
      );
      break;

    case ST_SETTINGS:
      display.drawSettingsMenu(settingsItems, SETTINGS_COUNT, settingsSel);
      break;

    case ST_SETTINGS_BRIGHTNESS:
      display.drawBrightness(display.contrast());
      break;

    case ST_SETTINGS_SOUND:
      display.drawSound(buzzer.isEnabled());
      break;

    case ST_SETTINGS_ABOUT:
      display.drawAbout();
      break;

    default:
      display.clear(); display.show();
      break;
  }
}

// ===================================================================
//  Animation frame counter
// ===================================================================

void updateAnimFrame() {
  unsigned long now = millis();
  if (now - lastAnim >= ANIM_INTERVAL) {
    animFrame++;
    lastAnim = now;
  }
}

// ===================================================================
//  Placeholder: receive laptop data over Wi‑Fi
//  Later:  implement a TCP/UDP server or WebSocket client
// ===================================================================
//  void receiveLaptopData() {
//    // Parse JSON / CBOR payload received from Python script
//    // e.g.  {"cpu":45.2,"ram":62.1,"gpu":78.3}
//    laptopCPU = ...;
//    laptopRAM = ...;
//    laptopGPU = ...;
//    laptopConnected = true;
//  }

// ===================================================================
//  Future expansion stubs
// ===================================================================
//  -- IR Remote -----------------------------------------------------
//  #ifdef FEATURE_IR_REMOTE
//  #include <IRremote.h>
//  void irRemoteTick() {
//    if (IrReceiver.decode()) {
//      // handle IR codes
//      IrReceiver.resume();
//    }
//  }
//  #endif

//  -- Games ---------------------------------------------------------
//  #ifdef FEATURE_GAMES
//  void gamesTick() {
//    // Simple games (Snake, Pong) rendered on the OLED
//  }
//  #endif

//  -- Sensors -------------------------------------------------------
//  #ifdef FEATURE_SENSORS
//  #include <DHT.h>
//  void sensorsTick() {
//    // Read DHT, BMP280, etc.
//  }
//  #endif

//  -- TFT Display ---------------------------------------------------
//  #ifdef FEATURE_TFT
//  // Replace SSD1306 initialisation with ILI9341 / ST7789
//  #endif

//  -- AI Assistant --------------------------------------------------
//  #ifdef FEATURE_AI
//  void aiTick() {
//    // voice recognition via I2S mic + Edge Impulse / TensorFlow Lite
//  }
//  #endif
