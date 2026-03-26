# Vidhya Smart Library Automation Station Firmware (ESP32)

Production-style PlatformIO firmware for the Vidhya Smart Library Station prototype.

## 1) Hardware Overview

- **MCU**: ESP32 DevKit V1 (`esp32dev`)
- **RFID**: MFRC522 (student Wild Card scan)
- **Barcode Scanner**: UART/TTL scanner (book scan)
- **Display**: SSD1306 0.96" OLED (I2C)
- **Feedback**: Green LED, Red LED, Buzzer
- **Mode control**: Optional button to toggle ISSUE/RETURN
- **Network**: Wi-Fi STA mode + HTTP API integration

## 2) Final Wiring Table (Recommended)

> Pin adjustment made: OLED SCL moved from GPIO22 to GPIO4 to avoid conflict with MFRC522 RST on GPIO22.

| Peripheral | Signal | ESP32 Pin | Notes |
|---|---|---:|---|
| MFRC522 | SDA / SS | GPIO5 | SPI CS |
| MFRC522 | SCK | GPIO18 | SPI clock |
| MFRC522 | MOSI | GPIO23 | SPI MOSI |
| MFRC522 | MISO | GPIO19 | SPI MISO |
| MFRC522 | RST | GPIO22 | Reader reset |
| Barcode Scanner | TX -> ESP32 RX | GPIO16 | UART2 RX |
| Barcode Scanner | RX <- ESP32 TX | GPIO17 | UART2 TX (optional) |
| OLED SSD1306 | SDA | GPIO21 | I2C data |
| OLED SSD1306 | SCL | GPIO4 | I2C clock (adjusted) |
| Green LED | Signal | GPIO25 | Success |
| Red LED | Signal | GPIO26 | Error |
| Buzzer | Signal | GPIO27 | Tone feedback |
| Mode Button (optional) | Signal | GPIO33 | Input pull-up, active LOW |

Power rails:
- RFID + OLED: 3.3V
- Barcode scanner: per module spec (often 5V)
- Common GND required

## 3) Firmware Architecture

```
firmware/esp32-vidhya-station/
  platformio.ini
  src/
    main.cpp
    config.h
    pins.h
    wifi_manager.h
    wifi_manager.cpp
    rfid_reader.h
    rfid_reader.cpp
    barcode_reader.h
    barcode_reader.cpp
    display_controller.h
    display_controller.cpp
    api_client.h
    api_client.cpp
    feedback.h
    feedback.cpp
    mode_manager.h
    mode_manager.cpp
    station_state.h
  README.md
```

### Module responsibilities

- `main.cpp`: state machine orchestration + flow control
- `wifi_manager.*`: Wi-Fi connection and reconnect behavior
- `rfid_reader.*`: MFRC522 card detection + UID formatting + duplicate debounce
- `barcode_reader.*`: robust UART barcode buffering, line-end and idle-timeout finalize
- `display_controller.*`: OLED status UI rendering
- `api_client.*`: HTTP POST for issue/return with standardized `ApiResult`
- `feedback.*`: LED and buzzer patterns for scan/success/error
- `mode_manager.*`: ISSUE/RETURN mode toggling via optional button
- `config.h`: environment and behavior tuning
- `pins.h`: all I/O mappings
- `station_state.h`: strongly typed state/mode enums

## 4) State Machine

`StationState` transitions:

1. `BOOT`
2. `CONNECTING_WIFI`
3. `WAITING_FOR_MODE`
4. `WAITING_FOR_STUDENT`
5. `WAITING_FOR_BOOK`
6. `SENDING_REQUEST`
7. `SHOWING_SUCCESS`
8. `SHOWING_ERROR`

Flow:
- Boot and initialize peripherals
- Attempt Wi-Fi connection and show status
- Select mode (button toggles, or defaults ISSUE)
- Scan student card via RFID UID
- Scan book via barcode UART
- POST to API endpoint based on mode
- Show result and feedback, then reset transaction

## 5) Setup Instructions

1. Install **PlatformIO** (VSCode extension or CLI).
2. Clone repository and open:
   ```bash
   cd firmware/esp32-vidhya-station
   ```
3. Edit configuration in `src/config.h`:
   - `WIFI_SSID`
   - `WIFI_PASSWORD`
   - `API_BASE_URL`
4. Wire hardware exactly per table above.
5. Connect ESP32 over USB.

## 6) Build / Upload

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```

## 7) API and Config Notes

API contract implemented:
- `POST /api/hardware/library/issue`
- `POST /api/hardware/library/return`

Payload:

```json
{
  "studentRfid": "85C310E3",
  "bookBarcode": "BC-VC-00012"
}
```

`ApiResult` captures:
- `success`
- `statusCode`
- `message`

If status is not `200`, firmware goes to error flow.

## 8) ISSUE and RETURN Modes

### ISSUE mode
- Display prompts: scan student -> scan book -> send issue request
- Success message: `Issued Successfully`

### RETURN mode
- Display prompts: scan student -> scan book -> send return request
- Success message: `Return Successful`

### Mode selection
- If `MODE_BUTTON_ENABLED = true`: short press button to toggle mode
- If disabled: firmware remains in default ISSUE mode

## 9) Troubleshooting

- **OLED blank**: verify I2C address (`0x3C`) and SDA/SCL wiring.
- **RFID not detected**: verify SPI wiring and 3.3V power.
- **Barcode not read**: verify UART TX/RX direction and scanner line termination settings.
- **Wi-Fi loops reconnecting**: check SSID/passphrase and signal quality.
- **API errors**: confirm backend URL includes protocol (`https://...`) and endpoint availability.
- **Repeated accidental card reads**: tune `RFID_DEBOUNCE_MS` in `config.h`.

## Library Assumptions

Pinned in `platformio.ini`:
- `miguelbalboa/MFRC522`
- `adafruit/Adafruit SSD1306`
- `adafruit/Adafruit GFX Library`

Core networking uses Arduino-ESP32 built-ins (`WiFi.h`, `HTTPClient.h`).
