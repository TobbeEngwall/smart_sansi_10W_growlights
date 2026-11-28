/*
 * KeyControl
 * Copyright (C) 2026 Tobias Engwall
 * Licensed under the GNU GPL v3 or later.
 */



#include <smart_sansi_10W_growlights.h>



Smart_12V_Light smart_12v_light;




void setup() {
  smart_12v_light.Setup();
}



void loop() {
  smart_12v_light.Update();
}