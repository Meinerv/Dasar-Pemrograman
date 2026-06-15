#ifndef RFIDREADER_H
#define RFIDREADER_H

#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

class RFIDReader {
private:
  MFRC522 reader;
  String lastUID;
public:
  RFIDReader(byte ssPin, byte rstPin);
  void begin();
  String readUID();
};

#endif