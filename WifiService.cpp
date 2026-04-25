#include "WifiService.h"
#include <ESP8266WiFi.h>
#include <Arduino.h>

void WifiService::connect(const char* ssid, const char* password) {
  Serial.print("Connexion WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnecté !");
  Serial.println(WiFi.localIP());
}

bool WifiService::isConnected() {
  return WiFi.status() == WL_CONNECTED;
}