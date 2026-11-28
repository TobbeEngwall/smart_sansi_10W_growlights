/*
smart_sansi_10W_growlights
Copyright (C) 2026 Tobias Engwall
Licensed under the GNU GPL v3 or later.
*/

#pragma once

#define ZIGBEE_PAIRING_MS           5000
#define ZIGBEE_IDENTIFY_PULSING_MS  250



class Smart_12V_Light {

  public:
    Smart_12V_Light();
    void Setup();
    void Update();

  private:
    // Define pins
    const int PIN_BUTTON_DIM = 0;
    const int PIN_BUTTON_PWR = 1;
    const int PIN_MOSFET = 2;

    // Button startup states
    enum ButtonState { OFF, PRESS, HOLD, RELEASE };
    ButtonState state_DIM = OFF;
    ButtonState state_PWR = OFF;
    int ms_both_held_start = 0;
    int ms_both_held = 0;

    // Light startup state
    bool turned_on = false;

    // Brightness startup level
    int current_brightness = 255; // Starts on MAX

    // Zigbee stuff
    bool pairing_mode = false;
    bool identify_mode = false;

    // Methods
    void read_buttons();
    void actions();
    void handle_zigbee();
    void update_PWM();

};