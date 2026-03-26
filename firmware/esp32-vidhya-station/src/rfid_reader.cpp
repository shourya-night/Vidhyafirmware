#include "rfid_reader.h"

RfidReader::RfidReader(uint8_t ssPin, uint8_t rstPin, uint32_t debounceMs)
    : ssPin_(ssPin),
      rstPin_(rstPin),
      debounceMs_(debounceMs),
      rfid_(ssPin, rstPin),
      lastUid_(""),
      lastReadMs_(0) {}

void RfidReader::begin() {
  SPI.begin();
  rfid_.PCD_Init();
  delay(4);
}

bool RfidReader::readCardUid(String& outUid) {
  if (!rfid_.PICC_IsNewCardPresent()) {
    return false;
  }

  if (!rfid_.PICC_ReadCardSerial()) {
    return false;
  }

  const String uid = uidToHex(rfid_.uid);
  rfid_.PICC_HaltA();
  rfid_.PCD_StopCrypto1();

  const uint32_t now = millis();
  if (uid == lastUid_ && (now - lastReadMs_) < debounceMs_) {
    return false;
  }

  lastUid_ = uid;
  lastReadMs_ = now;
  outUid = uid;
  return true;
}

String RfidReader::uidToHex(const MFRC522::Uid& uid) {
  String out;
  out.reserve(uid.size * 2);

  for (byte i = 0; i < uid.size; ++i) {
    if (uid.uidByte[i] < 0x10) {
      out += '0';
    }
    out += String(uid.uidByte[i], HEX);
  }

  out.toUpperCase();
  return out;
}
