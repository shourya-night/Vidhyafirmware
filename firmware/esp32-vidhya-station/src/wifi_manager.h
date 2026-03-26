#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>

class WiFiManager {
 public:
  WiFiManager(const char* ssid, const char* password, uint32_t retryIntervalMs,
              uint8_t maxAttemptsPerCycle);

  void begin();
  void update();
  bool isConnected() const;
  String statusText() const;
  IPAddress localIp() const;

 private:
  const char* ssid_;
  const char* password_;
  uint32_t retryIntervalMs_;
  uint8_t maxAttemptsPerCycle_;
  uint32_t lastConnectAttemptMs_;

  void attemptConnect();
};

#endif
