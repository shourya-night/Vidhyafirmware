#include "wifi_manager.h"

WiFiManager::WiFiManager(const char* ssid, const char* password, uint32_t retryIntervalMs,
                         uint8_t maxAttemptsPerCycle)
    : ssid_(ssid),
      password_(password),
      retryIntervalMs_(retryIntervalMs),
      maxAttemptsPerCycle_(maxAttemptsPerCycle),
      lastConnectAttemptMs_(0) {}

void WiFiManager::begin() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.persistent(false);
  attemptConnect();
}

void WiFiManager::update() {
  if (isConnected()) {
    return;
  }

  const uint32_t now = millis();
  if ((now - lastConnectAttemptMs_) >= retryIntervalMs_) {
    attemptConnect();
  }
}

bool WiFiManager::isConnected() const { return WiFi.status() == WL_CONNECTED; }

String WiFiManager::statusText() const {
  switch (WiFi.status()) {
    case WL_CONNECTED:
      return "Connected";
    case WL_IDLE_STATUS:
      return "Idle";
    case WL_NO_SSID_AVAIL:
      return "SSID not found";
    case WL_CONNECT_FAILED:
      return "Auth failed";
    case WL_CONNECTION_LOST:
      return "Connection lost";
    case WL_DISCONNECTED:
      return "Disconnected";
    default:
      return "Unknown";
  }
}

IPAddress WiFiManager::localIp() const { return WiFi.localIP(); }

void WiFiManager::attemptConnect() {
  lastConnectAttemptMs_ = millis();

  WiFi.disconnect(false, false);
  WiFi.begin(ssid_, password_);

  uint8_t attempts = 0;
  while (!isConnected() && attempts < maxAttemptsPerCycle_) {
    delay(250);
    ++attempts;
  }
}
