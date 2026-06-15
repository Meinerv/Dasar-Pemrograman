#include "display.h"

Display::Display() : lcd(0x27, 16, 2) {}

void Display::begin() {
  lcd.init();
  lcd.backlight();
}

void Display::show(const String &line1, const String &line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}