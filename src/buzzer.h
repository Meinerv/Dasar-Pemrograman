#ifndef BUZZER_H
#define BUZZER_H

#include <Arduino.h>

class Buzzer {
private:
  byte pin;
public:
  Buzzer(byte pinNumber);
  void begin();
  void beep(int duration = 150);
  void beepError(int duration = 350);
};

#endif