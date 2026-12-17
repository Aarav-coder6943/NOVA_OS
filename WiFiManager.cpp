#include "WiFiManager.h"

WiFiManager::WiFiManager() : _lastRetry(0), _connecting(false) {}

void WiFiManager::connect() {
  if (strlen(WIFI_SSID) == 0 || strcmp(WIFI_SSID, "your_SSID") == 0) return;
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  _connecting = true;
  _lastRetry  = millis();
}

void WiFiManager::disconnect() {
  WiFi.disconnect(true);
  _connecting = false;
}

void WiFiManager::tick() {
  if (_connecting && !WiFi.isConnected()) {
    if (millis() - _lastRetry > 30000) { // retry every 30 s
      WiFi.reconnect();
      _lastRetry = millis();
    }
  }
  if (WiFi.isConnected()) _connecting = false;
}

bool WiFiManager::isConnected() const { return WiFi.isConnected(); }
int WiFiManager::getRSSI() const { return WiFi.RSSI(); }

String WiFiManager::getSSID() const {
  return WiFi.isConnected() ? WiFi.SSID() : "";
}

IPAddress WiFiManager::getIP() const {
  return WiFi.localIP();
}
