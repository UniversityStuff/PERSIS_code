#include <Arduino.h>

#ifndef PT_TEMP_H
#define PT_TEMP_H

class PT_TEMP
{
public:
    PT_TEMP(){};

    void setup();
    void collectData();

    int16_t getTemp1();
    int16_t getTemp2();
    int16_t getTemp3();
    int16_t getTemp4();
    int16_t getTemp5();
    int16_t getTemp6();
};

#endif