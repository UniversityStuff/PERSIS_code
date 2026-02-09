#include <Arduino.h>

#ifndef PT_TEMP_SPI_H
#define PT_TEMP_SPI_H

class PT_TEMP_SPI
{
public:
    PT_TEMP_SPI(){};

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