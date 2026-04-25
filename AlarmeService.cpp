#include "AlarmeService.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Arduino.h>

AlarmeService::AlarmeService(const char* serverIP, int serverPort)
  : _serverIP(serverIP), _serverPort(serverPort) {}

void AlarmeService::verifierStatut() {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClient client;
  HTTPClient http;

  String url = "http://" + String(_serverIP) + ":" +
               String(_serverPort) + "/api/alarme/statut";

  http.begin(client, url);
  int code = http.GET();

  if (code == 200) {
    String reponse = http.getString();
    _alarmeActive = reponse.indexOf("true") != -1;
    Serial.println("Alarme : " + String(_alarmeActive ? "active" : "inactive"));
  }

  http.end();
}

bool AlarmeService::estActive() {
  return _alarmeActive;
}