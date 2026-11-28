/*
zigbee_functions
Copyright (C) 2026 Tobias Engwall
Licensed under the GNU GPL v3 or later.
*/

#include <Arduino.h>
#include <zigbee_functions.h>
#include <Zigbee.h>


// Defining variables
bool zigbee_state_latest = false;
uint8_t zigbee_level_latest = 0;
bool zigbee_identify = false;



// Creating the Zigbee endpoint
ZigbeeDimmableLight zbDimmableLight = ZigbeeDimmableLight(10);



void setLight(bool state, uint8_t level) {
  zigbee_state_latest = state;
  zigbee_level_latest = level;
}



// Create a task on identify call to handle the identify function
void identify(uint16_t time) {
  zigbee_identify = (time > 0);
}


void zigbee_setup() {

  // Set callback function for light change
  zbDimmableLight.onLightChange(setLight);

  // Optional: Set callback function for device identify
  zbDimmableLight.onIdentify(identify);

  // Optional: Set Zigbee device name and model
  zbDimmableLight.setManufacturerAndModel("T&M", "Sansi 10W Growlight");

  // Add endpoints to Zigbee Core
  Zigbee.addEndpoint(&zbDimmableLight);

  // When all EPs are registered, start Zigbee
  if (Zigbee.begin(ZIGBEE_ROUTER)) {
    Serial.println("Zigbee started");
  } else {
      Serial.println("Zigbee failed");
  }
}



void zigbee_readState(bool &state, uint8_t &level, bool &identify) {
  state = zigbee_state_latest;
  level = zigbee_level_latest;
  identify = zigbee_identify;
}



void zigbee_setState(bool state, uint8_t level) {
  zbDimmableLight.setLight(state, level);
}



void zigbee_pair() {
  Zigbee.factoryReset();
}