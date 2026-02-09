#ifndef THERMAL_CAM_LIB_H
#define THERMAL_CAM_LIB_H

#include <Arduino.h>

class Thermal_cam_lib
{

public:
    Thermal_cam_lib(){};
    void setup();
    String getImmage();
    uint16_t getTemp(int i);
};

#endif