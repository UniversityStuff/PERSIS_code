#ifndef UV_LED_H
#define UV_LED_H

#include <Arduino.h>

class UVLed
{
public:
    UVLed() {};
    void setup();
    void setUVLed(byte value);
};

#endif