#include <Arduino.h>

#ifndef PRESSURE_H
#define PRESSURE_H

class Pressure
{
public:
    Pressure(){};

    void setup();
    void collectData();
    int16_t getPressure();
};

#endif