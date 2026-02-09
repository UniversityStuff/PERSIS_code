#include <Arduino.h>

#ifndef IMU_H
#define IMU_H

class IMU
{
public:
    IMU(){};

    void setup();
    void collectData();
    int getDeviceID();
    int16_t getXAccel();
    int16_t getYAccel();
    int16_t getZAccel();
};

#endif