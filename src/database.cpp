#include "database.h"
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

database::database(String url) {
  webappUrl = url;
} 

bool database::kirimAbsensi(String uid) {

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  String url = webappUrl + "?rfid_uid=" + uid;

  Serial.println("Request URL:");
  Serial.println(url);

  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  http.begin(client, url);
  int httpCode = http.GET();

  if (httpCode != HTTP_CODE_OK) {
    Serial.print("HTTP Error: ");
    Serial.println(httpCode);
    http.end();
    return false;
  }

  String payload = http.getString();
  payload.trim();

  Serial.print("Payload: ");
  Serial.println(payload);

  if (httpCode == 200 && payload.indexOf("SUKSES") != -1) {
    return true; 
  } else {
    Serial.print("HTTP Error / Payload salah: ");
    Serial.println(httpCode);
    return false;
  }
  
  http.end();

}