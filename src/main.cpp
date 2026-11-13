
#include <Arduino.h>
#include <smart_sansi_10W_growlights.h>



void setup() {
  digitalWrite(PIN_MOSFET, LOW);
  pinMode(PIN_MOSFET, OUTPUT);
}



void loop() {
  float range = 10;
  for (int i = 0; i <= range; i++) {
    analogWrite(PIN_MOSFET, 255);
    delay(1000);
  }
}