#include "RFIDReader.h"

RFIDReader::RFIDReader(byte ssPin, byte rstPin) : reader(ssPin, rstPin) {}

void RFIDReader::begin() {
  SPI.begin();
  reader.PCD_Init();
}

String RFIDReader::readUID() {
  if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) {
    return "";
  }
  String uid = "";
  for (byte i = 0; i < reader.uid.size; i++) {
    if (reader.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(reader.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  reader.PICC_HaltA();
  return uid;
}