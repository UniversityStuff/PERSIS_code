#include <Arduino.h>

#ifndef TOF_H
#define TOF_H

class TOF
{
public:
    TOF(){};

    void setup(byte tofStatus);
    void collectData(byte tofStatus);

    uint16_t getDistance();
};

#endif