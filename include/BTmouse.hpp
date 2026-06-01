/*
This class defines the structures and interface for the bluetooth mouse
*/
#include <BleMouse.h>
#include <Arduino.h>

class BTmouse
{
private:
    // Period to send commands to PC
    int period;
    // Mouse that sends controls
    BleMouse mouse;
    // Is serial com enabled?
    bool serial;
    // Cached last command
    String command;
    
    bool moveEnable;

public:
    // Constructor
    BTmouse(bool serial, int period);
    
    void begin();

    // method for setting the frequency 
    void setPeriod(int time) {period = time;};

    virtual void move();

    virtual void loop();

    /*
    \brief Initializes serial communication through the terminal. 
    Sends a test message to confirm 
    */
    void initSerialComs();

    void closeSerialComs();

    // will be used for handling commands 
    String processSerialCommand();


    
};