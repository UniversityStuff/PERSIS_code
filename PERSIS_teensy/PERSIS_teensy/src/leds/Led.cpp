#include "leds/Led.h"
#include "Led.h"

void Led::setup()
{
    // pinMode(30, OUTPUT);
}

void Led::turnLedOn()
{
    // digitalWrite(30, HIGH);
    analogWrite(30, 255);
}

void Led::turnLedOff()
{
    // digitalWrite(30, LOW);
    analogWrite(30, 0);
}