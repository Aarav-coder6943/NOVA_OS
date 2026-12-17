#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <WiFi.h>
#include "config.h"

class WiFiManager {
public:
  WiFiManager();

  void connect();
  void disconnect();
  void tick();                         // non‑blocking connection retry

  bool      isConnected() const;
  int       getRSSI() const;
  String    getSSID() const;
  IPAddress getIP() const;

private:
  unsigned long _lastRetry;
  bool          _connecting;
};

#endif
