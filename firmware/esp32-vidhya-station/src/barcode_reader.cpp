#include "barcode_reader.h"

BarcodeReader::BarcodeReader(HardwareSerial& serial, uint32_t baudRate, int8_t rxPin, int8_t txPin,
                             uint32_t idleTimeoutMs, uint32_t interCharGuardMs,
                             uint32_t maxWaitMs, size_t maxLen)
    : serial_(serial),
      baudRate_(baudRate),
      rxPin_(rxPin),
      txPin_(txPin),
      idleTimeoutMs_(idleTimeoutMs),
      interCharGuardMs_(interCharGuardMs),
      maxWaitMs_(maxWaitMs),
      maxLen_(maxLen),
      buffer_(""),
      lastCharMs_(0) {}

void BarcodeReader::begin() { serial_.begin(baudRate_, SERIAL_8N1, rxPin_, txPin_); }

bool BarcodeReader::readBarcode(String& outBarcode) {
  const uint32_t now = millis();

  while (serial_.available()) {
    const char c = static_cast<char>(serial_.read());
    lastCharMs_ = millis();

    if (isTerminator(c)) {
      String candidate = buffer_;
      buffer_.clear();
      normalize(candidate);
      if (candidate.length() > 0) {
        outBarcode = candidate;
        return true;
      }
      continue;
    }

    if (buffer_.length() < maxLen_) {
      buffer_ += c;
    }
  }

  if (buffer_.length() == 0) {
    return false;
  }

  const uint32_t elapsedSinceChar = now - lastCharMs_;
  if (elapsedSinceChar >= idleTimeoutMs_ && elapsedSinceChar >= interCharGuardMs_) {
    String candidate = buffer_;
    buffer_.clear();
    normalize(candidate);
    if (candidate.length() > 0) {
      outBarcode = candidate;
      return true;
    }
  }

  if (elapsedSinceChar > maxWaitMs_) {
    buffer_.clear();
  }

  return false;
}

bool BarcodeReader::isTerminator(char c) const { return c == '\n' || c == '\r'; }

void BarcodeReader::normalize(String& value) {
  value.trim();
  value.replace("\r", "");
  value.replace("\n", "");
}
