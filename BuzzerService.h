#pragma once
#include <Arduino.h>

class BuzzerService {
public:
  BuzzerService(int pin);
  void activer(int frequence = 1000, int duree = 3000);

private:
  int _pin;
};