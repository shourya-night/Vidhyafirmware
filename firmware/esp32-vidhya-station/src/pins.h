#ifndef PINS_H
#define PINS_H

#include <Arduino.h>

namespace Pins {

// RFID MFRC522 (SPI)
static const uint8_t RFID_SS = 5;
static const uint8_t RFID_RST = 22;
static const uint8_t RFID_SCK = 18;
static const uint8_t RFID_MISO = 19;
static const uint8_t RFID_MOSI = 23;

// Barcode scanner UART
static const uint8_t BARCODE_UART_RX = 16;  // ESP32 RX <- scanner TX
static const uint8_t BARCODE_UART_TX = 17;  // ESP32 TX -> scanner RX (optional)

// OLED SSD1306 (I2C)
static const uint8_t OLED_SDA = 21;
// Adjusted from default 22 to avoid conflict with RFID_RST.
static const uint8_t OLED_SCL = 4;
static const uint8_t OLED_I2C_ADDRESS = 0x3C;

// Feedback outputs
static const uint8_t GREEN_LED = 25;
static const uint8_t RED_LED = 26;
static const uint8_t BUZZER = 27;

// Optional mode button (wired to GND, internal pull-up enabled)
static const uint8_t MODE_BUTTON = 33;

}  // namespace Pins

#endif
