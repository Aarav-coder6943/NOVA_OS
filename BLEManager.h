#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include "config.h"

// Simple BLE skeleton – advertises as "NOVA OS"
// Future:  implement GATT server for phone notifications

class BLEManager {
public:
  BLEManager();
  void begin(const char* deviceName);
  void end();
  bool isConnected() const;

  // Placeholder getters (values reported by phone companion)
  const char* phoneName() const;
  int         phoneBattery() const;

  // Internal – call from loop to keep BLE stack alive
  void tick();

private:
  bool   _connected;
  char   _phoneName[32];
  int    _phoneBat;
};

#endif
