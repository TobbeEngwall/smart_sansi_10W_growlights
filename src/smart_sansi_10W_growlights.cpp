/*
smart_sansi_10W_growlights
Copyright (C) 2026 Tobias Engwall
Licensed under the GNU GPL v3 or later.
*/

#include <Arduino.h>
#include <smart_sansi_10W_growlights.h>
#include <zigbee_functions.h>

 
 
 Smart_12V_Light::Smart_12V_Light() {
}



void Smart_12V_Light::Setup() {

  Serial.begin(115200);
  
  
  // Buttons
  pinMode(PIN_BUTTON_DIM, INPUT_PULLUP);
  pinMode(PIN_BUTTON_PWR, INPUT_PULLUP);

  // Zigbee setup
  zigbee_setup();
  
}



void Smart_12V_Light::Update() {

  read_buttons();
  actions();
  handle_zigbee();
  update_PWM();

}



void Smart_12V_Light::read_buttons() {

  // DIM BUTTON
  if (digitalRead(PIN_BUTTON_DIM) == LOW) {
    if (state_DIM == OFF) {                            // OFF --> PRESS
      state_DIM = PRESS;
    }
    else if (state_DIM == PRESS) {                     // PRESS --> HOLD
      state_DIM = HOLD;
    }
  }
  // If we see 3.3V...
  else {
    if (state_DIM == PRESS || state_DIM == HOLD) {    // PRESS/HOLD --> RELEASE
      state_DIM = RELEASE;
    }
    else {
      state_DIM = OFF;                                 // RELEASE --> OFF
    }
  }

  // PWR BUTTON
  if (digitalRead(PIN_BUTTON_PWR) == LOW) {
    if (state_PWR == OFF) {                            // OFF --> PRESS
      state_PWR = PRESS;
    }
    else if (state_PWR == PRESS) {                     // PRESS --> HOLD
      state_PWR = HOLD;
    }
  }
  // If we see 3.3V...
  else {
    if (state_PWR == PRESS || state_PWR == HOLD) {    // PRESS/HOLD --> RELEASE
      state_PWR = RELEASE;
    }
    else {
      state_PWR = OFF;                                 // RELEASE --> OFF
    }
  }

}




void Smart_12V_Light::actions() {

  // Entering Zigbee pairing
  if (state_PWR == HOLD && state_DIM == HOLD && pairing_mode == false) {

    if (ms_both_held_start == 0){
      ms_both_held_start = millis();
      return;
    }

    else if (millis() - ms_both_held_start >= ZIGBEE_PAIRING_MS){
      pairing_mode = true;
      ms_both_held_start = 0;
      zigbee_pair();
      printf("PAIRING STARTED\n");
    }

    else {
      return;
    }
  }

  else {
    ms_both_held_start = 0;
  }

  // Dimming light
  if (state_DIM == PRESS && turned_on) {
    const int levels[] = {5, 50, 120, 255};
    int next = 5;

    for (int level : levels) {
      if (level > current_brightness) {
        next = level;
        break;
      }
    }
    current_brightness = next;
    printf("Pressed DIM\n");
  }

  // Power ON/OFF
  if (state_PWR == PRESS){
    turned_on = !turned_on;
    printf("Pressed PWR\n");
  }

}



void Smart_12V_Light::handle_zigbee() {

  static bool state_prev;
  static bool state;
  static uint8_t level_prev;
  static uint8_t level;
  static bool identify;

  state_prev = state;
  level_prev = level;

  zigbee_readState(state, level, identify);

  // If change in state
  if (state != turned_on) {
    // Zigbee has changed
    if (state != state_prev) {
      turned_on = state;
    }
    // Local has changed
    else {
      if (turned_on) {
        zigbee_setState(true, current_brightness);
      }
      else {
        zigbee_setState(false, 0);
      }
    }
    printf("New state: %d\n", state);
  }

  // If change in level (when ON)
  else if (turned_on && level != current_brightness) {
    // Zigbee has changed
    if (level != level_prev) {
      current_brightness = level;
    }
    // Local has changed
    else {
      zigbee_setState(true, current_brightness);
    }
    printf("New brightness: %d\n", current_brightness);
  }

  identify_mode = identify;

}



void Smart_12V_Light::update_PWM() {

  if (identify_mode) {
    static uint32_t last_pulse = 0;
    static bool pulse_on = false;

    if (millis() - last_pulse >= ZIGBEE_IDENTIFY_PULSING_MS) {
      last_pulse = millis();
      pulse_on = !pulse_on;
    }

    analogWrite(PIN_MOSFET, pulse_on ? 255 : 0);
    return;
  }

  if (turned_on) {
    analogWrite(PIN_MOSFET, current_brightness);
  }
  else{
    analogWrite(PIN_MOSFET, 0);
  }

}