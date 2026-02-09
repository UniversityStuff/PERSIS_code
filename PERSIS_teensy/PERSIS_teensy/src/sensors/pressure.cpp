#include <Arduino.h>
#include <Wire.h>
#include "pressure.h"

#define PRESSURE_ADRESS 0x28

byte p_h;
byte p_l;
int16_t output;
float pressure;

void Pressure::setup()
{
  Wire.begin();
}

int16_t Pressure::getPressure()
{
  return pressure * 10;
}

void Pressure::collectData()
{
  Wire.requestFrom(PRESSURE_ADRESS, 2);
  while (Wire.available())
  {
    p_h = Wire.read();
    p_l = Wire.read();

    output = (p_h << 8) | p_l;

    pressure = ((output - 1638.0) * (15.0 - 0.0)) / (14745.0 - 1638.0) * 68.9475729;
  }
}
