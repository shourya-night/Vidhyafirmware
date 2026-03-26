#ifndef MODE_MANAGER_H
#define MODE_MANAGER_H

#include <Arduino.h>

#include "station_state.h"

class ModeManager {
 public:
  ModeManager(uint8_t buttonPin, bool buttonEnabled);

  void begin();
  void update();
  OperationMode mode() const;
  const char* modeLabel() const;

 private:
  uint8_t buttonPin_;
  bool buttonEnabled_;
  OperationMode mode_;
  bool lastButtonState_;
  uint32_t lastDebounceMs_;

  static const uint16_t DEBOUNCE_MS = 60;
};

#endif
