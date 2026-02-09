#include <Arduino.h>

#ifndef VALVES_H
#define VALVES_H

#include <Arduino.h>

class Valves
{
public:
    Valves() {};
    void setup();
    void open();
    void close();
};

#endif