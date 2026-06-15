#include "Buzzer.h"

Buzzer::Buzzer(byte pinNumber) : pin(pinNumber) {}

void Buzzer::begin() {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
}

void Buzzer::beep(int duration) {
  digitalWrite(pin, HIGH);
  delay(duration);
  digitalWrite(pin, LOW);
}

void Buzzer::beepError(int duration) {
  digitalWrite(pin, HIGH);
  delay(duration);
  digitalWrite(pin, LOW);
  delay(80);
  digitalWrite(pin, HIGH);
  delay(duration / 2);
  digitalWrite(pin, LOW);
}