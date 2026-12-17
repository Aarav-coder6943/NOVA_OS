#include "BuzzerManager.h"

// ==================================================================
//  BuzzerManager – non-blocking tone playback
// ==================================================================

BuzzerManager::BuzzerManager(uint8_t pin)
  : _pin(pin), _enabled(true), _playing(false), _toneUntil(0) {}

void BuzzerManager::begin() {
  pinMode(_pin, OUTPUT);
  digitalWrite(_pin, LOW);
}

void BuzzerManager::setEnabled(bool on) {
  _enabled = on;
  if (!on) { noTone(_pin); _playing = false; }
}
bool BuzzerManager::isEnabled() const { return _enabled; }

// ------------------------------------------------------------------
//  Internal – start a tone and record when it should stop
// ------------------------------------------------------------------
void BuzzerManager::startTone(uint16_t freq, uint16_t dur) {
  if (!_enabled) return;
  tone(_pin, freq);
  _toneUntil = millis() + dur;
  _playing   = true;
}

// ------------------------------------------------------------------
//  Public sound effects  (blocking calls during boot are fine;
//  tick() is used elsewhere to let the note finish without delay())
// ------------------------------------------------------------------
void BuzzerManager::playStartup() {
  startTone(523, 100); delay(110);
  startTone(659, 100); delay(110);
  startTone(784, 100); delay(110);
  startTone(1047, 250);
}

void BuzzerManager::playClick() {
  startTone(1200, 40);
}

void BuzzerManager::playSuccess() {
  startTone(880, 100); delay(110);
  startTone(1100, 200);
}

void BuzzerManager::playError() {
  startTone(200, 150); delay(160);
  startTone(150, 250);
}

// ------------------------------------------------------------------
//  tick() – call from loop(); cuts the tone when its duration ends
// ------------------------------------------------------------------
void BuzzerManager::tick() {
  if (_playing && millis() >= _toneUntil) {
    noTone(_pin);
    _playing = false;
  }
}
