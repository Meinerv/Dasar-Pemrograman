#include <Arduino.h>
#include <WiFi.h>

#include "RFIDReader.h"
#include "Display.h"
#include "Buzzer.h"
#include "database.h"

#define SS_PIN      5
#define RST_PIN     4
#define BUZZER_PIN 27

const char* WIFI_SSID = "Minerva";
const char* WIFI_PASS = "";

const String WEBAPP_URL =
"https://script.google.com/macros/s/AKfycbwlxf2F1RmBmHsl0S1G8vwDjb8hiZON4UvOHXN0uHikqpE91KPjiL4-2uPIjRZz7cMnsQ/exec";


RFIDReader rfid(SS_PIN, RST_PIN);
Display display;
Buzzer buzzer(BUZZER_PIN);
database db(WEBAPP_URL);

String lastUID = "";
unsigned long lastScanTime = 0;
const unsigned long scanInterval = 2000;

struct LogAbsen {
  String uid;
  unsigned long waktu;
};

const int MAX_HISTORY = 50; 
LogAbsen historyLog[MAX_HISTORY];
int historyIndex = 0;

const unsigned long COOLDOWN_TIME = 5400000; 

bool isLockedOut(String uid) {
  unsigned long now = millis();
  for (int i = 0; i < MAX_HISTORY; i++) {
    if (historyLog[i].uid == uid) {
      if (now - historyLog[i].waktu < COOLDOWN_TIME) {
        return true; 
      }
    }
  }
  return false;
}

void addToHistory(String uid) {
  historyLog[historyIndex].uid = uid;
  historyLog[historyIndex].waktu = millis();
  
  historyIndex = (historyIndex + 1) % MAX_HISTORY; 
}

void setup() {
  Serial.begin(115200);

  display.begin();
  buzzer.begin();
  rfid.begin();

  display.show("Sistem Absensi", "Inisialisasi...");
  delay(1500);

  display.show("Menghubungkan", "WiFi...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  int attempt = 0;
  while (WiFi.status() != WL_CONNECTED && attempt < 20) {
    delay(500);
    Serial.print(".");
    attempt++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Terhubung");
    display.show("WiFi Terhubung", WiFi.localIP().toString());
    buzzer.beep();
  } else {
    Serial.println("\nWiFi Gagal");
    display.show("WiFi Gagal", "Cek Jaringan");
    buzzer.beepError();
  }

  delay(2000);
  display.show("Siap Absensi", "Tempelkan Kartu");
}

void loop() {

  String currentUID = rfid.readUID();

  if (currentUID.length() > 0) {
    unsigned long now = millis();

    if (currentUID != lastUID || (now - lastScanTime) > scanInterval) {

      lastUID = currentUID;
      lastScanTime = now;

      Serial.print("UID: ");
      Serial.println(currentUID);

      if (isLockedOut(currentUID)) {
        Serial.println("Absensi Ditolak: Cooldown 1.5 Jam");
        display.show("SUDAH ABSEN", "Tunggu 1.5 Jam");
        buzzer.beepError();
        
        delay(2000); 
        display.show("Siap Absensi", "Tempelkan Kartu");
       
        return; 
      }

      display.show("Mengirim...", currentUID);

      if (WiFi.status() == WL_CONNECTED) {

        bool status = db.kirimAbsensi(currentUID);

        Serial.print("Status Absensi: ");
        Serial.println(status ? "SUCCESS" : "ERROR");

        if (status) {
          
          display.show("ABSEN BERHASIL", "Terima Kasih");
          buzzer.beep();
        } else {
          display.show("ABSEN GAGAL", "Coba Lagi");
          buzzer.beepError();
        }
      } else {
        display.show("ERROR", "WiFi Putus");
        buzzer.beepError();
      }

      delay(2000);
      display.show("Siap Absensi", "Tempelkan Kartu");
      lastUID = "";
    }
  }

  delay(50);
}