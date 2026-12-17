#ifndef WEATHER_MANAGER_H
#define WEATHER_MANAGER_H

#include <Arduino.h>
#include "config.h"

class WeatherManager {
public:
  WeatherManager();

  void request();                     // start an HTTP fetch
  void tick();                        // call from loop; processes response
  bool isReady() const;               // data available
  bool isFetching() const;            // request in flight

  float    temperature() const;
  int      humidity() const;
  const char* condition() const;

private:
  void parse(const char* json);
  static const char* wmoCodeToCondition(uint8_t code);

  // Timing
  unsigned long _lastFetch;
  bool          _fetching;

  // Data
  float  _temp;
  int    _humid;
  char   _condition[24];
  bool   _ready;
};

#endif
