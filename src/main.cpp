#include <Arduino.h>

void setup() {
  Serial.begin(9600);
  Serial.println("Hello world...");
}

void loop() {
  delay(2000);
  Serial.println("(Hi again!)");
}