#ifndef LED_H
#define LED_H

#include <Arduino.h>

class Led
{
public:
    Led() {};
    void setup();
    void turnLedOn();
    void turnLedOff();
};

#endif