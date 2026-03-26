#ifndef DISPLAY_CONTROLLER_H
#define DISPLAY_CONTROLLER_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>

class DisplayController {
 public:
  DisplayController(uint8_t i2cAddr, uint8_t sdaPin, uint8_t sclPin);

  bool begin();
  void showBoot();
  void showWiFiStatus(const String& status);
  void showMode(const char* modeLabel);
  void showScanStudent(const char* modeLabel);
  void showStudentOk(const String& uid);
  void showScanBook();
  void showSending(const char* modeLabel);
  void showSuccess(const String& message);
  void showError(const String& message);

 private:
  uint8_t i2cAddr_;
  uint8_t sdaPin_;
  uint8_t sclPin_;
  Adafruit_SSD1306 display_;

  void renderLines(const String& l1, const String& l2 = "", const String& l3 = "");
};

#endif
