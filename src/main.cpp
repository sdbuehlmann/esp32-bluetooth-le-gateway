#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "victron_bluetooth_handling.h"

#ifndef WIFI_SSID
#error "config.h missing or WIFI_SSID not defined"
#endif

#ifndef WIFI_PASS
#error "config.h missing or WIFI_PASS not defined"
#endif

const char* ssid = WIFI_SSID;
const char* password = WIFI_PASS;

WiFiServer server(80);

void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WLAN \"" + String(ssid) + "\"");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWLAN verbunden");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void handleClient() {
  WiFiClient client = server.available();
  if (!client) return;

  client.setTimeout(200); // wichtig gegen Blockieren

  String requestLine = client.readStringUntil('\r');
  client.readStringUntil('\n'); // Zeilenende

  Serial.println("Handle REST request " + requestLine);

  if (requestLine.startsWith("GET /bluetooth/devices")) {

    std::vector<VictronDevice> victronDevices = scanVictronBluetoothDevices();

    String body = "{";
    body += "\"devices\":[";
    for (size_t i = 0; i < victronDevices.size(); i++) {
      body += victronDevices[i].toJson();
      if (i + 1 < victronDevices.size()) {
        body += ",";
      }
    }
    body += "]";
    body += "}";

    client.println("HTTP/1.1 200 OK");
    client.println("Content-Type: application/json");
    client.println("Connection: close");
    client.println();
    client.println(body);
  } 
  else {
    client.println("HTTP/1.1 404 Not Found");
    client.println("Connection: close");
    client.println();
  }

  delay(1);
  client.stop();
}


void setup() {
  Serial.begin(9600);
  Serial.println("Hello world...");

  setupVictronBluetoothHandling();
  setupWiFi();
}

void loop() {
  handleClient();
}