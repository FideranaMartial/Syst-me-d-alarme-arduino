#include "DetectionService.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Arduino.h>

DetectionService::DetectionService(const char* serverIP, int serverPort)
  : _serverIP(serverIP), _serverPort(serverPort) {}

void DetectionService::envoyerDetection() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClient client;
  HTTPClient http;

  String url = "http://" + String(_serverIP) + ":" +
               String(_serverPort) + "/api/detection";

  http.begin(client, url);
  http.addHeader("Content-Type", "application/json");
  int code = http.POST("{}");

  if (code == 200) {
    Serial.println("Détection envoyée !");
  }

  http.end();
}