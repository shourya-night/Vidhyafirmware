#include "display_controller.h"

#include <Wire.h>

DisplayController::DisplayController(uint8_t i2cAddr, uint8_t sdaPin, uint8_t sclPin)
    : i2cAddr_(i2cAddr),
      sdaPin_(sdaPin),
      sclPin_(sclPin),
      display_(128, 64, &Wire, -1) {}

bool DisplayController::begin() {
  Wire.begin(sdaPin_, sclPin_);
  if (!display_.begin(SSD1306_SWITCHCAPVCC, i2cAddr_)) {
    return false;
  }

  display_.clearDisplay();
  display_.setTextColor(SSD1306_WHITE);
  display_.display();
  return true;
}

void DisplayController::showBoot() { renderLines("VIDHYA", "Smart Library", "Station Booting"); }

void DisplayController::showWiFiStatus(const String& status) {
  renderLines("VIDHYA", "Connecting WiFi...", status);
}

void DisplayController::showMode(const char* modeLabel) {
  renderLines("Ready", String("Mode: ") + modeLabel, "Press btn to toggle");
}

void DisplayController::showScanStudent(const char* modeLabel) {
  renderLines(String("Mode: ") + modeLabel, "Scan Student Card");
}

void DisplayController::showStudentOk(const String& uid) {
  renderLines("Student OK", uid.substring(0, 12));
}

void DisplayController::showScanBook() { renderLines("Scan Book", "Waiting barcode..."); }

void DisplayController::showSending(const char* modeLabel) {
  renderLines(String("Mode: ") + modeLabel, "Sending Request...");
}

void DisplayController::showSuccess(const String& message) { renderLines("Success", message); }

void DisplayController::showError(const String& message) { renderLines("Error", message); }

void DisplayController::renderLines(const String& l1, const String& l2, const String& l3) {
  display_.clearDisplay();
  display_.setTextSize(1);
  display_.setCursor(0, 0);
  display_.println(l1);
  display_.setCursor(0, 20);
  display_.println(l2);
  display_.setCursor(0, 40);
  display_.println(l3);
  display_.display();
}
