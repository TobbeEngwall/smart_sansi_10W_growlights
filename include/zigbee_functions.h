/*
zigbee_functions
Copyright (C) 2026 Tobias Engwall
Licensed under the GNU GPL v3 or later.
*/

#pragma once

#include <stdint.h>



void zigbee_setup();
void zigbee_readState(bool &state, uint8_t &level, bool &identify);   // Read current zigbee state
void zigbee_setState(bool state, uint8_t level);      // Update zigbee from local state
void zigbee_pair();