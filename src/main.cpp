#include <Arduino.h>
#include <BTmouse.hpp>

const int TIME_DELAY = 5;
const int MOVEMENT = 100;

/*
Global Variables 
*/
BTmouse mouse(true, 5000); 


void setup() 
{
  mouse.begin();
}

void loop() 
{
  mouse.loop();
}

