#include <Arduino.h>
#include "UVLed.h"

// We use the port 22
// https://www.pjrc.com/teensy/td_pulse.html
// 0 to 256

void UVLed::setup()
{
    pinMode(22, OUTPUT);
}

void UVLed::setUVLed(byte value)
{
    analogWrite(22, value);
}