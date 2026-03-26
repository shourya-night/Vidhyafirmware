#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

namespace Config {

// Wi-Fi credentials
static const char* WIFI_SSID = "YOUR_WIFI_SSID";
static const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Backend configuration
static const char* API_BASE_URL = "https://your-domain.com";
static const uint16_t API_TIMEOUT_MS = 7000;

// Feature toggles
static const bool MODE_BUTTON_ENABLED = true;

// Runtime tuning
static const uint32_t WIFI_RETRY_INTERVAL_MS = 5000;
static const uint8_t WIFI_MAX_ATTEMPTS_PER_CYCLE = 20;

static const uint32_t RFID_DEBOUNCE_MS = 1800;

static const uint32_t BARCODE_IDLE_TIMEOUT_MS = 120;
static const uint32_t BARCODE_INTERCHAR_GUARD_MS = 15;
static const uint32_t BARCODE_MAX_WAIT_MS = 3500;
static const size_t BARCODE_MAX_LEN = 64;

static const uint32_t FEEDBACK_DISPLAY_HOLD_MS = 1800;

}  // namespace Config

#endif
