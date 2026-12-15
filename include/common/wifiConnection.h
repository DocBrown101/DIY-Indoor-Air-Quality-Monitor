#pragma once

#if defined(ESP32)
  #define DEVICE "ESP32"
  #include <WiFi.h>
#elif defined(ESP8266)
  #define DEVICE "ESP8266"
  #include <ESP8266WiFi.h>
#else
  #error "Unsupported platform"
#endif

#include "debug.h"
#include "wifiCredentials.h"

namespace WiFiConfig {
  constexpr unsigned long CONNECT_TIMEOUT_MS = 5000;
}

bool connectWiFi() {
  debugPrintf("[WiFi] Device: %s – connecting to \"%s\"...\n",
    DEVICE,
    WIFI_SSID
  );

  WiFi.persistent(false);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  if (WiFi.waitForConnectResult(WiFiConfig::CONNECT_TIMEOUT_MS) != WL_CONNECTED) {
    debugPrintln("[WiFi] Connection failed or timed out.");
    return false;
  }

  debugPrintf("[WiFi] Connected to %s (IP: %s)\n",
    WiFi.SSID().c_str(),
    WiFi.localIP().toString().c_str()
  );
  return true;
}

void disconnectWiFi() {
  WiFi.disconnect();
  WiFi.mode(WIFI_OFF);
  debugPrintln("[WiFi] Disconnected.");
}

/** @return Current signal strength in dBm (0 = not connected) */
int8_t getSignalStrength() {
  return WiFi.isConnected() ? WiFi.RSSI() : 0;
}

/** @return true if currently connected */
bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}
