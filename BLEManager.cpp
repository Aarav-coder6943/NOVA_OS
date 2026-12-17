#include "BLEManager.h"

// ==================================================================
//  BLEManager – Bluetooth Low Energy skeleton
//
//  Currently only initialises the radio and advertises the device
//  name.  A full GATT server can be added under the
//  "FEATURE_PHONE_NOTIFICATIONS" flag.
//
//  Placeholder values are returned for phoneName / phoneBattery.
// ==================================================================

// #define FEATURE_PHONE_NOTIFICATIONS
#ifdef FEATURE_PHONE_NOTIFICATIONS
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

static BLEManager* _self = nullptr;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer*) override { if (_self) _self->_connected = true; }
  void onDisconnect(BLEServer*) override { if (_self) _self->_connected = false; }
};
#endif

BLEManager::BLEManager() : _connected(false), _phoneBat(-1) {
  _phoneName[0] = '\0';
}

void BLEManager::begin(const char* deviceName) {
#ifdef FEATURE_PHONE_NOTIFICATIONS
  _self = this;
  BLEDevice::init(deviceName);
  BLEServer* srv = BLEDevice::createServer();
  srv->setCallbacks(new MyServerCallbacks());
  // Services / characteristics would be added here
  BLEDevice::startAdvertising();
#endif
  // For now, return placeholder data
  snprintf(_phoneName, sizeof _phoneName, "Pixel 7 Pro");
  _phoneBat = 82;
}

void BLEManager::end() {
#ifdef FEATURE_PHONE_NOTIFICATIONS
  BLEDevice::deinit(false);
#endif
  _connected = false;
}

bool BLEManager::isConnected() const { return _connected; }

const char* BLEManager::phoneName() const { return _phoneName; }
int BLEManager::phoneBattery() const { return _phoneBat; }

void BLEManager::tick() {
  // BLE stack polling would go here
}
