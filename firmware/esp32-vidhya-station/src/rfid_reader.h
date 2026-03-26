#ifndef RFID_READER_H
#define RFID_READER_H

#include <Arduino.h>
#include <MFRC522.h>
#include <SPI.h>

class RfidReader {
 public:
  RfidReader(uint8_t ssPin, uint8_t rstPin, uint32_t debounceMs);

  void begin();
  bool readCardUid(String& outUid);

 private:
  uint8_t ssPin_;
  uint8_t rstPin_;
  uint32_t debounceMs_;
  MFRC522 rfid_;

  String lastUid_;
  uint32_t lastReadMs_;

  static String uidToHex(const MFRC522::Uid& uid);
};

#endif
