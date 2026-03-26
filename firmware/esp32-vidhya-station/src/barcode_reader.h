#ifndef BARCODE_READER_H
#define BARCODE_READER_H

#include <Arduino.h>

class BarcodeReader {
 public:
  BarcodeReader(HardwareSerial& serial, uint32_t baudRate, int8_t rxPin, int8_t txPin,
                uint32_t idleTimeoutMs, uint32_t interCharGuardMs, uint32_t maxWaitMs,
                size_t maxLen);

  void begin();
  bool readBarcode(String& outBarcode);

 private:
  HardwareSerial& serial_;
  uint32_t baudRate_;
  int8_t rxPin_;
  int8_t txPin_;
  uint32_t idleTimeoutMs_;
  uint32_t interCharGuardMs_;
  uint32_t maxWaitMs_;
  size_t maxLen_;

  String buffer_;
  uint32_t lastCharMs_;

  bool isTerminator(char c) const;
  static void normalize(String& value);
};

#endif
