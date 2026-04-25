#include "config.h"
#include "WifiService.h"
#include "AlarmeService.h"
#include "DetectionService.h"
#include "BuzzerService.h"

WifiService      wifiService;
AlarmeService    alarmeService(SERVER_IP, SERVER_PORT);
DetectionService detectionService(SERVER_IP, SERVER_PORT);
BuzzerService    buzzerService(BUZZER_PIN);

int  etatPrecedent = LOW;
unsigned long dernierCheck = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIR_PIN, INPUT);

  wifiService.connect(SSID, PASSWORD);

  Serial.println("Calibration PIR 30s...");
  delay(30000);
  Serial.println("Système prêt !");
}

void loop() {
  unsigned long maintenant = millis();
  if (maintenant - dernierCheck >= INTERVAL_CHECK) {
    dernierCheck = maintenant;
    alarmeService.verifierStatut();
  }

  if (alarmeService.estActive()) {
    int mouvement = digitalRead(PIR_PIN);

    if (mouvement == HIGH && etatPrecedent == LOW) {
      Serial.println("Mouvement détecté !");
      detectionService.envoyerDetection();
      buzzerService.activer();
      etatPrecedent = HIGH;
    }

    if (mouvement == LOW) {
      etatPrecedent = LOW;
    }
  }
}