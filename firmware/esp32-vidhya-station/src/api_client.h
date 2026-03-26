#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>

struct ApiResult {
  bool success;
  int statusCode;
  String message;
};

class ApiClient {
 public:
  ApiClient(const String& baseUrl, uint16_t timeoutMs);

  ApiResult sendIssueRequest(const String& studentUid, const String& barcode);
  ApiResult sendReturnRequest(const String& studentUid, const String& barcode);

 private:
  String baseUrl_;
  uint16_t timeoutMs_;

  ApiResult post(const String& endpoint, const String& studentUid, const String& barcode);
};

#endif
