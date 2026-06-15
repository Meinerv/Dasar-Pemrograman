#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

class Display {
private:
  LiquidCrystal_I2C lcd;
public:
  Display();
  void begin();
  void show(const String &line1, const String &line2);
};

#endif