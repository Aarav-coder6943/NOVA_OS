#include "WeatherManager.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ==================================================================
//  WeatherManager – fetches & parses Open-Meteo forecasts
//
//  Uses the *free* Open-Meteo API (no registration needed).
//  Endpoint:  api.open-meteo.com
// ==================================================================

WeatherManager::WeatherManager()
  : _lastFetch(0), _fetching(false),
    _temp(0), _humid(0), _ready(false) {
  _condition[0] = '\0';
}

void WeatherManager::request() {
  if (_fetching) return;

  if (WiFi.isConnected()) {
    _fetching = true;
    _ready    = false;
  }
}

void WeatherManager::tick() {
  // Auto-refresh every WEATHER_INTERVAL
  if (!_fetching && WiFi.isConnected() &&
      millis() - _lastFetch >= WEATHER_INTERVAL) {
    request();
  }
  if (!_fetching) return;

  // Non-blocking: the HTTP request is synchronous but short.
  // For a truly non-blocking approach, we could use AsyncHTTPClient.
  HTTPClient http;
  http.setTimeout(5000);

  bool ok = false;
  if (http.begin(WEATHER_URL)) {
    int code = http.GET();
    if (code == 200) {
      String body = http.getString();
      parse(body.c_str());
      ok = true;
    }
    http.end();
  }

  _fetching = false;
  _lastFetch = millis();

  if (ok) _ready = true;
}

bool WeatherManager::isReady() const     { return _ready; }
bool WeatherManager::isFetching() const  { return _fetching; }
float WeatherManager::temperature() const { return _temp; }
int WeatherManager::humidity() const     { return _humid; }
const char* WeatherManager::condition() const { return _condition; }

// ────────── JSON parser ──────────

void WeatherManager::parse(const char* json) {
  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, json);
  if (err) return;

  // current_weather.temperature
  float t = doc["current_weather"]["temperature"];
  if (!isnan(t)) _temp = t;

  // hourly – pick first element
  JsonArray tArr = doc["hourly"]["temperature_2m"];
  JsonArray hArr = doc["hourly"]["relative_humidity_2m"];
  JsonArray wArr = doc["hourly"]["weathercode"];

  // Use index that matches the current hour (approximate)
  int idx = 0;
  if (tArr.size() > 0) {
    // try to align index
    unsigned long now = millis() / 3600000UL; // hours since boot
    idx = min((int)now, (int)tArr.size() - 1);
  }

  if (hArr.size() > idx) _humid = hArr[idx] | 0;

  if (wArr.size() > idx) {
    uint8_t code = wArr[idx] | 0;
    snprintf(_condition, sizeof _condition, "%s", wmoCodeToCondition(code));
  }

  // Overwrite temp with current_weather if available (more precise)
  float ct = doc["current_weather"]["temperature"];
  if (!isnan(ct)) _temp = ct;
}

// ────────── WMO weather-code → short text ──────────

const char* WeatherManager::wmoCodeToCondition(uint8_t code) {
  if (code == 0)                     return "Clear";
  if (code <= 3)                     return "Cloudy";
  if (code <= 29)                    return "Fog";
  if (code <= 39)                    return "Drizzle";
  if (code <= 49)                    return "Rain";
  if (code <= 59)                    return "Showers";
  if (code <= 69)                    return "Snow";
  if (code <= 79)                    return "Sleet";
  if (code <= 84)                    return "Drizzle";
  if (code <= 99)                    return "Storm";
  return "---";
}
