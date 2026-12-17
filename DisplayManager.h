#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "config.h"

// ------------------------------------------------------------------
//  16×16 monochrome icon bitmaps (horizontal byte-packing)
// ------------------------------------------------------------------
extern const unsigned char PROGMEM icon_phone[];
extern const unsigned char PROGMEM icon_laptop[];
extern const unsigned char PROGMEM icon_wifi[];
extern const unsigned char PROGMEM icon_weather[];
extern const unsigned char PROGMEM icon_settings[];
extern const unsigned char PROGMEM icon_battery[];

class DisplayManager {
public:
  DisplayManager();
  bool begin();

  void clear();
  void show();

  // ––––– Screen drawers –––––
  void drawBoot(uint8_t step);               // step 0..4
  void drawHome(bool wifiOk, bool btOk, float temp, bool haveTemp);
  void drawMenu(const char* items[], uint8_t count, uint8_t sel, uint16_t frame);
  void drawPhone(bool btOk, const char* name, int bat);
  void drawLaptop(bool connected, float cpu, float ram, float gpu);
  void drawWiFi(const char* ssid, int rssi, const IPAddress& ip);
  void drawWeather(float temp, const char* cond, int humid, bool loading, uint16_t frame);
  void drawSettingsMenu(const char* items[], uint8_t count, uint8_t sel);
  void drawBrightness(uint8_t val);
  void drawSound(bool on);
  void drawAbout();

  // ––––– Utilities –––––
  void setContrast(uint8_t val);
  uint8_t contrast() const;
  int16_t textWidth(const char* s);

  // ––––– Icons –––––
  void drawPhoneIcon(int16_t x, int16_t y, uint16_t color);
  void drawLaptopIcon(int16_t x, int16_t y, uint16_t color);
  void drawWiFiIcon(int16_t x, int16_t y, uint16_t color, bool filled = true);
  void drawWeatherIcon(int16_t x, int16_t y, uint16_t color);
  void drawSettingsIcon(int16_t x, int16_t y, uint16_t color);
  void drawBatteryIcon(int16_t x, int16_t y, uint8_t pct, uint16_t color);

private:
  void centreText(const char* s, int16_t y, uint8_t sz = 1);
  void drawSignalBars(int16_t x, int16_t y, int rssi);

  Adafruit_SSD1306 _d;
  uint8_t _contrast;
};

#endif
