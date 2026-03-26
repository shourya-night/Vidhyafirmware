#ifndef FEEDBACK_H
#define FEEDBACK_H

#include <Arduino.h>

class Feedback {
 public:
  Feedback(uint8_t greenLedPin, uint8_t redLedPin, uint8_t buzzerPin);

  void begin();
  void clear();
  void scanAck();
  void success();
  void error();

 private:
  uint8_t greenLedPin_;
  uint8_t redLedPin_;
  uint8_t buzzerPin_;

  void toneMs(uint16_t frequency, uint16_t durationMs);
};

#endif
