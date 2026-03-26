#include "mode_manager.h"

ModeManager::ModeManager(uint8_t buttonPin, bool buttonEnabled)
    : buttonPin_(buttonPin),
      buttonEnabled_(buttonEnabled),
      mode_(OperationMode::ISSUE),
      lastButtonState_(HIGH),
      lastDebounceMs_(0) {}

void ModeManager::begin() {
  if (!buttonEnabled_) {
    return;
  }

  pinMode(buttonPin_, INPUT_PULLUP);
  lastButtonState_ = digitalRead(buttonPin_);
}

void ModeManager::update() {
  if (!buttonEnabled_) {
    return;
  }

  const bool currentState = digitalRead(buttonPin_);
  if (currentState == lastButtonState_) {
    return;
  }

  const uint32_t now = millis();
  if ((now - lastDebounceMs_) < DEBOUNCE_MS) {
    return;
  }

  lastDebounceMs_ = now;
  lastButtonState_ = currentState;

  if (currentState == LOW) {
    mode_ = (mode_ == OperationMode::ISSUE) ? OperationMode::RETURN_BOOK : OperationMode::ISSUE;
  }
}

OperationMode ModeManager::mode() const { return mode_; }

const char* ModeManager::modeLabel() const {
  return mode_ == OperationMode::ISSUE ? "ISSUE" : "RETURN";
}
