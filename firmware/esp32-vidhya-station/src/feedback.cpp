#include "feedback.h"

Feedback::Feedback(uint8_t greenLedPin, uint8_t redLedPin, uint8_t buzzerPin)
    : greenLedPin_(greenLedPin), redLedPin_(redLedPin), buzzerPin_(buzzerPin) {}

void Feedback::begin() {
  pinMode(greenLedPin_, OUTPUT);
  pinMode(redLedPin_, OUTPUT);
  pinMode(buzzerPin_, OUTPUT);
  clear();
}

void Feedback::clear() {
  digitalWrite(greenLedPin_, LOW);
  digitalWrite(redLedPin_, LOW);
  noTone(buzzerPin_);
}

void Feedback::scanAck() { toneMs(2200, 90); }

void Feedback::success() {
  clear();
  digitalWrite(greenLedPin_, HIGH);
  toneMs(2400, 90);
  delay(90);
  toneMs(2800, 120);
}

void Feedback::error() {
  clear();
  digitalWrite(redLedPin_, HIGH);
  toneMs(400, 450);
}

void Feedback::toneMs(uint16_t frequency, uint16_t durationMs) {
  tone(buzzerPin_, frequency, durationMs);
  delay(durationMs + 10);
  noTone(buzzerPin_);
}
