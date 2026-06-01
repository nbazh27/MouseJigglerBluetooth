/*
Class implementation for BTmouse
*/
#include <BTmouse.hpp>
#include <BleMouse.h>
#include <Arduino.h>
#include <cstdlib>


// Constructor 
BTmouse::BTmouse(bool serialCom , int period)
    // initializer list, mouse is created before the constructor
    : mouse("Logitech USB Mouse", "Logitech Inc.", 100)
{        
    this->period = period;

    // Check for serial communication 
    serial = serialCom; 
    if(serial){
        BTmouse::initSerialComs();
    }

    moveEnable = true;
}

void BTmouse::begin() 
{
    // Initializes BT functionality of mouse
    mouse.begin();
}

void BTmouse::loop() {
    if (mouse.isConnected()) {
        // Serial.println("Device is connected");
        if (moveEnable) {
            move();
        }
    } 

    else {
        // Serial.println("device is not connected");
        // do nothing 
    }
}

void BTmouse::move() {
    // Keep track of the last time the mouse moved (static keeps this value between function calls)
    static unsigned long lastMoveTime = 0;
    unsigned long currentTime = millis();

    // // 1. CHECK FOR INPUT: If a character is waiting in the terminal, handle it immediately
    if (Serial.available() > 0) {
        // Read the character so it doesn't loop forever, then hand it off
        BTmouse::processSerialCommand(); 
        
        // We return early this loop iteration so we don't accidentally 
        // move the mouse while responding to a command.
        return; 
    }

    // 2. TIMED MOVEMENT: Whether 'serial' mode is active or not, 
    // we move the mouse every time 'period' milliseconds have passed.
    if (currentTime - lastMoveTime >= period) {
        if (mouse.isConnected()) {
            mouse.move(100, -100);
        }
        
        // TODO: embedded so be careful of overflow
        lastMoveTime = currentTime; 
    }
}

void BTmouse::initSerialComs() {
    serial = true;
    Serial.begin(115200);
    Serial.setTimeout(1500);
    Serial.println("Serial COM started"); 
 
}

String BTmouse::processSerialCommand() {
    String input = Serial.readStringUntil('\n');
    input.trim();
    Serial.print("Recieved: ");
    Serial.println(input);
    Serial.print("\r");
    command = input;
    // TODO: enable on and off command 
    return input;
}

