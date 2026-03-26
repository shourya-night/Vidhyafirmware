#include "api_client.h"

#include <HTTPClient.h>
#include <WiFi.h>

ApiClient::ApiClient(const String& baseUrl, uint16_t timeoutMs)
    : baseUrl_(baseUrl), timeoutMs_(timeoutMs) {}

ApiResult ApiClient::sendIssueRequest(const String& studentUid, const String& barcode) {
  return post("/api/hardware/library/issue", studentUid, barcode);
}

ApiResult ApiClient::sendReturnRequest(const String& studentUid, const String& barcode) {
  return post("/api/hardware/library/return", studentUid, barcode);
}

ApiResult ApiClient::post(const String& endpoint, const String& studentUid, const String& barcode) {
  if (WiFi.status() != WL_CONNECTED) {
    return {false, 0, "WiFi disconnected"};
  }

  HTTPClient http;
  const String url = baseUrl_ + endpoint;

  if (!http.begin(url)) {
    return {false, -1, "HTTP begin failed"};
  }

  http.setTimeout(timeoutMs_);
  http.addHeader("Content-Type", "application/json");

  const String payload = String("{\"studentRfid\":\"") + studentUid +
                         "\",\"bookBarcode\":\"" + barcode + "\"}";

  const int statusCode = http.POST(payload);
  const String body = http.getString();
  http.end();

  if (statusCode == 200) {
    return {true, statusCode, "OK"};
  }

  if (statusCode <= 0) {
    return {false, statusCode, "HTTP timeout/failure"};
  }

  String message = "HTTP " + String(statusCode);
  if (body.length() > 0) {
    message += " " + body.substring(0, 60);
  }
  return {false, statusCode, message};
}
