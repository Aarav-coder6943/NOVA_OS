#include "DisplayManager.h"
#include <Wire.h>

// ===================================================================
//  16×16 monochrome bitmap data  (horizontal, MSB-first)
// ===================================================================

//  Handset / Phone
const unsigned char PROGMEM icon_phone[] = {
  0x00, 0x00, 0x0F, 0xC0, 0x1F, 0xE0, 0x10, 0x10,
  0x10, 0x10, 0x13, 0x90, 0x13, 0x90, 0x13, 0x90,
  0x13, 0x90, 0x13, 0x90, 0x10, 0x10, 0x10, 0x10,
  0x1F, 0xE0, 0x0F, 0xC0, 0x00, 0x00, 0x00, 0x00
};

//  Laptop
const unsigned char PROGMEM icon_laptop[] = {
  0x00, 0x00, 0x3F, 0xF0, 0x60, 0x18, 0x40, 0x08,
  0x40, 0x08, 0x40, 0x08, 0x40, 0x08, 0x40, 0x08,
  0x40, 0x08, 0x60, 0x18, 0x3F, 0xF0, 0x00, 0x00,
  0x3F, 0xF8, 0x3F, 0xF8, 0x00, 0x00, 0x00, 0x00
};

//  Wi-Fi glyph
const unsigned char PROGMEM icon_wifi[] = {
  0x00, 0x00, 0x07, 0xC0, 0x38, 0x38, 0xC0, 0x06,
  0x07, 0xC0, 0x18, 0x30, 0x01, 0x00, 0x03, 0x80,
  0x03, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

//  Sun / Weather
const unsigned char PROGMEM icon_weather[] = {
  0x01, 0x00, 0x02, 0x80, 0x04, 0x40, 0x07, 0xC0,
  0x0F, 0xE0, 0x0F, 0xE0, 0x1F, 0xF0, 0x1F, 0xF0,
  0x1F, 0xF0, 0x0F, 0xE0, 0x0F, 0xE0, 0x07, 0xC0,
  0x04, 0x40, 0x02, 0x80, 0x01, 0x00, 0x00, 0x00
};

//  Gear / Settings
const unsigned char PROGMEM icon_settings[] = {
  0x03, 0x80, 0x06, 0xC0, 0x1C, 0x70, 0x18, 0x30,
  0x39, 0x38, 0x3F, 0xF8, 0x18, 0x30, 0x0E, 0xE0,
  0x0E, 0xE0, 0x18, 0x30, 0x3F, 0xF8, 0x39, 0x38,
  0x18, 0x30, 0x1C, 0x70, 0x06, 0xC0, 0x03, 0x80
};

//  Battery shell
const unsigned char PROGMEM icon_battery[] = {
  0x00, 0x00, 0x3F, 0xF8, 0x40, 0x04, 0x40, 0x04,
  0x40, 0x04, 0x40, 0x04, 0x40, 0x04, 0x40, 0x04,
  0x40, 0x04, 0x40, 0x04, 0x40, 0x04, 0x40, 0x04,
  0x40, 0x04, 0x3F, 0xF8, 0x00, 0x00, 0x00, 0x00
};

// ===================================================================
//  DisplayManager implementation
// ===================================================================

DisplayManager::DisplayManager() : _contrast(128) {}

bool DisplayManager::begin() {
  Wire.begin(PIN_OLED_SDA, PIN_OLED_SCL);
  Wire.setClock(I2C_SPEED);
  bool ok = _d.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR, false, false);
  if (!ok) return false;
  _d.clearDisplay();
  _d.setTextWrap(false);
  _d.cp437(true);
  _d.display();
  setContrast(_contrast);
  return true;
}

void DisplayManager::clear() { _d.clearDisplay(); }
void DisplayManager::show()  { _d.display(); }

void DisplayManager::setContrast(uint8_t val) {
  _contrast = val;
  _d.ssd1306_command(SSD1306_SETCONTRAST);
  _d.ssd1306_command(val);
}
uint8_t DisplayManager::contrast() const { return _contrast; }

int16_t DisplayManager::textWidth(const char* s) {
  int16_t x, y; uint16_t w, h;
  _d.getTextBounds(s, 0, 0, &x, &y, &w, &h);
  return w;
}

// ────────── helpers ──────────

void DisplayManager::centreText(const char* s, int16_t y, uint8_t sz) {
  _d.setTextSize(sz);
  int16_t w = textWidth(s);
  _d.setCursor((OLED_WIDTH - w) / 2, y);
  _d.print(s);
}

// ────────── Boot screen ──────────

void DisplayManager::drawBoot(uint8_t step) {
  clear();
  _d.setTextColor(SSD1306_WHITE);

  // Title
  _d.setTextSize(2);
  centreText("NOVA OS", 4);

  // Subtitle
  _d.setTextSize(1);
  centreText("Initializing...", 22);

  // Status lines – step 0: none checked, 1: OLED, 2: +WiFi, 3: +Bluetooth
  const char* lines[] = { " OLED", " Wi-Fi", " Bluetooth" };
  for (uint8_t i = 0; i < 3; i++) {
    _d.setCursor(30, 36 + i * 9);
    _d.print(lines[i]);
    if (step > i) {
      _d.setCursor(88, 36 + i * 9);
      _d.print((char)0xFB);
    }
  }

  // Ready state
  if (step >= 3) {
    _d.setTextSize(2);
    centreText("Ready", 54);
  }

  show();
}

// ────────── Home dashboard ──────────

void DisplayManager::drawHome(bool wifiOk, bool btOk, float temp, bool haveTemp) {
  clear();
  _d.setTextColor(SSD1306_WHITE);

  // Top bar – Wi‑Fi / Bluetooth indicators + battery
  _d.setTextSize(1);
  if (wifiOk) { _d.setCursor(0, 0); _d.print("W"); }
  else        { _d.setCursor(0, 0); _d.print("w"); }

  if (btOk) { _d.setCursor(12, 0); _d.print("B"); }
  else      { _d.setCursor(12, 0); _d.print("b"); }

  drawBatteryIcon(112, 1, 75, SSD1306_WHITE);

  // Device name – large
  _d.setTextSize(3);
  centreText(DEVICE_NAME, 16);

  // Divider line
  _d.drawFastHLine(0, 42, OLED_WIDTH, SSD1306_WHITE);

  // Bottom row – weather
  _d.setTextSize(1);
  if (haveTemp) {
    char buf[16]; snprintf(buf, sizeof buf, "%.0f`  ", temp);
    _d.setCursor(4, 50);
    _d.print(buf);
  } else {
    _d.setCursor(4, 50);
    _d.print("--`");
  }

  // Futuristic extras line
  _d.setCursor(70, 50);
  _d.print("v"); _d.print(FW_VERSION);

  show();
}

// ────────── Menu ──────────

void DisplayManager::drawMenu(const char* items[], uint8_t count, uint8_t sel, uint16_t frame) {
  clear();
  _d.setTextColor(SSD1306_WHITE);

  // Title bar
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  MENU");
  _d.drawFastHLine(0, 10, OLED_WIDTH, SSD1306_WHITE);

  for (uint8_t i = 0; i < count && i < 5; i++) {
    int16_t y = 14 + i * 10;
    if (y + 10 >= OLED_HEIGHT) break;

    // Highlighted row
    uint16_t fg, bg;
    if (i == sel) {
      _d.fillRect(0, y - 1, OLED_WIDTH, 10, SSD1306_WHITE);
      fg = SSD1306_BLACK;
      bg = SSD1306_WHITE;
    } else {
      fg = SSD1306_WHITE;
      bg = SSD1306_BLACK;
    }
    _d.setTextColor(fg, bg);

    // Icon
    switch (i) {
      case 0: drawPhoneIcon(2, y, fg); break;
      case 1: drawLaptopIcon(2, y, fg); break;
      case 2: drawWiFiIcon(2, y, fg); break;
      case 3: drawWeatherIcon(2, y, fg); break;
      case 4: drawSettingsIcon(2, y, fg); break;
    }

    // Label
    _d.setCursor(22, y + 1);
    _d.print(items[i]);
  }

  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);

  // Bottom hint
  _d.setCursor(0, OLED_HEIGHT - 8);
  _d.print("SP:Next  LP:Select");
  show();
}

// ────────── Phone Companion ──────────

void DisplayManager::drawPhone(bool btOk, const char* name, int bat) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Phone Companion");

  drawPhoneIcon(56, 8, SSD1306_WHITE);

  _d.setCursor(0, 28);
  _d.print("BT: ");
  if (btOk) { _d.print("Connected"); }
  else      { _d.print("Disconnected"); }

  _d.setCursor(0, 38);
  _d.print("Phone: "); _d.print(name ? name : "---");

  _d.setCursor(0, 48);
  _d.print("Battery: ");
  if (bat >= 0) { _d.print(bat); _d.print("%"); }
  else          { _d.print("--%"); }

  show();
}

// ────────── Laptop Companion ──────────

void DisplayManager::drawLaptop(bool connected, float cpu, float ram, float gpu) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Laptop Companion");

  drawLaptopIcon(56, 8, SSD1306_WHITE);

  _d.setCursor(0, 26);
  _d.print("CPU: ");
  if (connected) { _d.print(cpu, 1); _d.print("%"); }
  else           { _d.print("--%"); }

  _d.setCursor(0, 36);
  _d.print("RAM: ");
  if (connected) { _d.print(ram, 1); _d.print("%"); }
  else           { _d.print("--%"); }

  _d.setCursor(0, 46);
  _d.print("GPU: ");
  if (connected) { _d.print(gpu, 0); _d.print("`C"); }
  else           { _d.print("--`C"); }

  _d.setCursor(80, 26);
  _d.print("Link:");
  if (connected) { _d.print("ON"); }
  else           { _d.print("OFF"); }

  show();
}

// ────────── Wi-Fi Page ──────────

void DisplayManager::drawWiFi(const char* ssid, int rssi, const IPAddress& ip) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Wi-Fi");

  drawWiFiIcon(56, 8, SSD1306_WHITE);

  _d.setCursor(0, 26);
  _d.print("SSID: "); _d.print(ssid ? ssid : "---");

  _d.setCursor(0, 36);
  _d.print("RSSI: "); _d.print(rssi); _d.print(" dBm");

  // Signal bar
  drawSignalBars(90, 36, rssi);

  _d.setCursor(0, 46);
  _d.print("IP:   ");
  if (ssid && strlen(ssid) > 0) { _d.print(ip); }
  else                          { _d.print("---"); }

  show();
}

// ────────── Weather ──────────

void DisplayManager::drawWeather(float temp, const char* cond, int humid,
                                  bool loading, uint16_t frame) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Weather");

  drawWeatherIcon(56, 8, SSD1306_WHITE);

  if (loading) {
    // Spinner
    const char spin[] = "|/-\\";
    _d.setTextSize(2);
    _d.setCursor(56, 36);
    _d.print(spin[(frame / 6) % 4]);
    _d.setTextSize(1);
    _d.setCursor(44, 52);
    _d.print("Fetching...");
  } else {
    // Temperature – large
    _d.setTextSize(2);
    char buf[16]; snprintf(buf, sizeof buf, "%.0f`", temp);
    centreText(buf, 26);

    _d.setTextSize(1);
    _d.setCursor(4, 48);
    _d.print(cond ? cond : "---");

    _d.setCursor(80, 48);
    _d.print("H: "); _d.print(humid); _d.print("%");
  }

  show();
}

// ────────── Settings Menu ──────────

void DisplayManager::drawSettingsMenu(const char* items[], uint8_t count, uint8_t sel) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Settings");

  _d.drawFastHLine(0, 10, OLED_WIDTH, SSD1306_WHITE);

  for (uint8_t i = 0; i < count; i++) {
    int16_t y = 16 + i * 16;
    if (i == sel) {
      _d.fillRect(0, y - 1, OLED_WIDTH, 14, SSD1306_WHITE);
      _d.setTextColor(SSD1306_BLACK);
    } else {
      _d.setTextColor(SSD1306_WHITE);
    }
    _d.setCursor(12, y + 2);
    _d.print(items[i]);
  }

  _d.setTextColor(SSD1306_WHITE);
  show();
}

// ────────── Brightness ──────────

void DisplayManager::drawBrightness(uint8_t val) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Brightness");

  // Visual bar
  _d.drawRect(10, 24, 108, 12, SSD1306_WHITE);
  _d.fillRect(12, 26, (uint16_t)val * 104 / 255, 8, SSD1306_WHITE);

  _d.setTextSize(2);
  char buf[8]; snprintf(buf, sizeof buf, "%d%%", val * 100 / 255);
  centreText(buf, 42);

  _d.setTextSize(1);
  _d.setCursor(0, OLED_HEIGHT - 8);
  _d.print("SP:Adj  LP:Back");
  show();
}

// ────────── Sound ──────────

void DisplayManager::drawSound(bool on) {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);
  _d.setCursor(0, 0);
  _d.print("  Sound");

  _d.setTextSize(2);
  centreText(on ? "ON" : "OFF", 24);

  _d.setTextSize(1);
  _d.setCursor(0, 48);
  _d.print("SP:Toggle  LP:Back");
  show();
}

// ────────── About ──────────

void DisplayManager::drawAbout() {
  clear();
  _d.setTextColor(SSD1306_WHITE);
  _d.setTextSize(1);

  _d.setCursor(0, 2);
  _d.print("  ABOUT NOVA");

  _d.drawFastHLine(0, 12, OLED_WIDTH, SSD1306_WHITE);

  _d.setCursor(0, 20);
  _d.print("Device : " DEVICE_NAME);
  _d.setCursor(0, 30);
  _d.print("Version: " FW_VERSION);
  _d.setCursor(0, 40);
  _d.print(" Chip  : ESP32");
  _d.setCursor(0, 50);
  _d.print("Display: SSD1306 128x64");

  show();
}

// ────────── Icon drawers (GFX primitives) ──────────

void DisplayManager::drawPhoneIcon(int16_t x, int16_t y, uint16_t c) {
  _d.drawBitmap(x, y, icon_phone, 16, 16, c);
}
void DisplayManager::drawLaptopIcon(int16_t x, int16_t y, uint16_t c) {
  _d.drawBitmap(x, y, icon_laptop, 16, 16, c);
}
void DisplayManager::drawWiFiIcon(int16_t x, int16_t y, uint16_t c, bool filled) {
  _d.drawBitmap(x, y, icon_wifi, 16, 16, c);
}
void DisplayManager::drawWeatherIcon(int16_t x, int16_t y, uint16_t c) {
  _d.drawBitmap(x, y, icon_weather, 16, 16, c);
}
void DisplayManager::drawSettingsIcon(int16_t x, int16_t y, uint16_t c) {
  _d.drawBitmap(x, y, icon_settings, 16, 16, c);
}

void DisplayManager::drawBatteryIcon(int16_t x, int16_t y, uint8_t pct, uint16_t c) {
  _d.drawBitmap(x, y, icon_battery, 16, 16, c);
  uint8_t fillW = constrain(pct, 0, 100) * 10 / 100; // max 10px
  _d.fillRect(x + 3, y + 4, fillW, 8, c);
}

// ────────── Signal bars ──────────

void DisplayManager::drawSignalBars(int16_t x, int16_t y, int rssi) {
  uint8_t bars;
  if (rssi >= -50)      bars = 4;
  else if (rssi >= -65) bars = 3;
  else if (rssi >= -80) bars = 2;
  else if (rssi >= -95) bars = 1;
  else                  bars = 0;

  for (uint8_t i = 0; i < 4; i++) {
    uint8_t h = 2 + i * 2;
    _d.drawRect(x + i * 5, y + 8 - h, 3, h, SSD1306_WHITE);
    if (i < bars) _d.fillRect(x + i * 5 + 1, y + 9 - h, 1, h - 1, SSD1306_WHITE);
  }
}
