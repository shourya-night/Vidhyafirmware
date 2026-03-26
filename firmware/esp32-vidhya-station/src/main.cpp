#include <Arduino.h>

#include "api_client.h"
#include "barcode_reader.h"
#include "config.h"
#include "display_controller.h"
#include "feedback.h"
#include "mode_manager.h"
#include "pins.h"
#include "rfid_reader.h"
#include "station_state.h"
#include "wifi_manager.h"

WiFiManager wifiManager(Config::WIFI_SSID, Config::WIFI_PASSWORD, Config::WIFI_RETRY_INTERVAL_MS,
                        Config::WIFI_MAX_ATTEMPTS_PER_CYCLE);
ModeManager modeManager(Pins::MODE_BUTTON, Config::MODE_BUTTON_ENABLED);
RfidReader rfidReader(Pins::RFID_SS, Pins::RFID_RST, Config::RFID_DEBOUNCE_MS);
HardwareSerial barcodeSerial(2);
BarcodeReader barcodeReader(barcodeSerial, 9600, Pins::BARCODE_UART_RX, Pins::BARCODE_UART_TX,
                            Config::BARCODE_IDLE_TIMEOUT_MS,
                            Config::BARCODE_INTERCHAR_GUARD_MS,
                            Config::BARCODE_MAX_WAIT_MS, Config::BARCODE_MAX_LEN);
DisplayController display(Pins::OLED_I2C_ADDRESS, Pins::OLED_SDA, Pins::OLED_SCL);
Feedback feedback(Pins::GREEN_LED, Pins::RED_LED, Pins::BUZZER);
ApiClient apiClient(Config::API_BASE_URL, Config::API_TIMEOUT_MS);

StationState state = StationState::BOOT;
String currentStudentUid;
String currentBarcode;
String lastError;
uint32_t stateEnteredMs = 0;

void setState(StationState newState) {
  state = newState;
  stateEnteredMs = millis();
}

void resetTransaction() {
  currentStudentUid = "";
  currentBarcode = "";
  feedback.clear();
  setState(StationState::WAITING_FOR_STUDENT);
  display.showScanStudent(modeManager.modeLabel());
}

void setup() {
  Serial.begin(115200);

  feedback.begin();
  modeManager.begin();
  rfidReader.begin();
  barcodeReader.begin();

  if (!display.begin()) {
    Serial.println("OLED init failed.");
  }

  display.showBoot();
  wifiManager.begin();
  setState(StationState::CONNECTING_WIFI);
}

void loop() {
  wifiManager.update();
  modeManager.update();

  switch (state) {
    case StationState::BOOT:
      setState(StationState::CONNECTING_WIFI);
      break;

    case StationState::CONNECTING_WIFI:
      display.showWiFiStatus(wifiManager.statusText());
      if (wifiManager.isConnected()) {
        display.showMode(modeManager.modeLabel());
        setState(StationState::WAITING_FOR_MODE);
      }
      break;

    case StationState::WAITING_FOR_MODE:
      if (!wifiManager.isConnected()) {
        display.showError("WiFi Disconnected");
        setState(StationState::CONNECTING_WIFI);
        break;
      }

      display.showMode(modeManager.modeLabel());
      if (millis() - stateEnteredMs > 700) {
        resetTransaction();
      }
      break;

    case StationState::WAITING_FOR_STUDENT: {
      if (!wifiManager.isConnected()) {
        lastError = "WiFi Disconnected";
        setState(StationState::SHOWING_ERROR);
        break;
      }

      String uid;
      if (rfidReader.readCardUid(uid)) {
        if (uid.isEmpty()) {
          lastError = "Invalid card";
          setState(StationState::SHOWING_ERROR);
          break;
        }

        currentStudentUid = uid;
        display.showStudentOk(currentStudentUid);
        feedback.scanAck();
        delay(250);
        display.showScanBook();
        setState(StationState::WAITING_FOR_BOOK);
      }
      break;
    }

    case StationState::WAITING_FOR_BOOK: {
      if (!wifiManager.isConnected()) {
        lastError = "WiFi Disconnected";
        setState(StationState::SHOWING_ERROR);
        break;
      }

      String barcode;
      if (barcodeReader.readBarcode(barcode)) {
        if (barcode.isEmpty()) {
          lastError = "Empty barcode";
          setState(StationState::SHOWING_ERROR);
          break;
        }

        currentBarcode = barcode;
        feedback.scanAck();
        setState(StationState::SENDING_REQUEST);
      }
      break;
    }

    case StationState::SENDING_REQUEST: {
      display.showSending(modeManager.modeLabel());
      ApiResult result;
      if (modeManager.mode() == OperationMode::ISSUE) {
        result = apiClient.sendIssueRequest(currentStudentUid, currentBarcode);
      } else {
        result = apiClient.sendReturnRequest(currentStudentUid, currentBarcode);
      }

      if (result.success) {
        const String successMessage =
            (modeManager.mode() == OperationMode::ISSUE) ? "Issued Successfully"
                                                         : "Return Successful";
        display.showSuccess(successMessage);
        feedback.success();
        setState(StationState::SHOWING_SUCCESS);
      } else {
        lastError = result.message;
        setState(StationState::SHOWING_ERROR);
      }
      break;
    }

    case StationState::SHOWING_SUCCESS:
      if (millis() - stateEnteredMs >= Config::FEEDBACK_DISPLAY_HOLD_MS) {
        resetTransaction();
      }
      break;

    case StationState::SHOWING_ERROR:
      display.showError(lastError);
      feedback.error();
      delay(200);
      if (millis() - stateEnteredMs >= Config::FEEDBACK_DISPLAY_HOLD_MS) {
        resetTransaction();
      }
      break;

    default:
      setState(StationState::WAITING_FOR_STUDENT);
      break;
  }

  delay(10);
}
