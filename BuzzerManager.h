#ifndef BUZZER_MANAGER_H
#define BUZZER_MANAGER_H

#include "config.h"

class BuzzerManager {
public:
  explicit BuzzerManager(uint8_t pin);
  void begin();

  void playStartup();
  void playClick();
  void playSuccess();
  void playError();

  void setEnabled(bool on);
  bool isEnabled() const;

  void tick();

private:
  void startTone(uint16_t freq, uint16_t dur);

  uint8_t _pin;
  bool    _enabled;
  bool    _playing;
  unsigned long _toneUntil;
};

#endif
