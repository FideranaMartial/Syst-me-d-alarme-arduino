#include "BuzzerService.h"

BuzzerService::BuzzerService(int pin) : _pin(pin) {
  pinMode(_pin, OUTPUT);
}

void BuzzerService::activer(int frequence, int duree) {
  tone(_pin, frequence, duree);
  delay(duree);
  noTone(_pin);
}