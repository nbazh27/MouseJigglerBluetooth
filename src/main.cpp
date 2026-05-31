#include <Arduino.h>
// #include <Serial.h> 
#include <BleMouse.h>

const int TIME_DELAY = 5;
const int MOVEMENT = 100;

/*
Global Variables 
*/
BleMouse bleMouse("Logitech USB Mouse", "Logitech",100);



void setup() 
{
  // start debug serial messages
  Serial.begin(115200);
  Serial.println("Serial communication Established ");
  bleMouse.begin();
}

bool left = true;
void loop() {
  // put your main code here, to run repeatedly:
  while (bleMouse.isConnected()) 
  {
    sleep(TIME_DELAY);
    if (left) 
    {
      left = false;
      bleMouse.move(-MOVEMENT, MOVEMENT);
      Serial.println("Moving Left");
    } 
    else 
    {
      left = true;
      bleMouse.move(MOVEMENT, -MOVEMENT);
      Serial.println("Moving Right");

    }
  }
  Serial.println("Bluetooth connection not established");
}

