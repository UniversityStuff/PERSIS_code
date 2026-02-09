#include "valves/valves.h"
#include "valves.h"

#define IN1 37
#define IN2 36

void Valves::setup()
{
    pinMode(IN1, OUTPUT);
    pinMode(IN2, OUTPUT);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
}

void Valves::open()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
}

void Valves::close()
{
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
}




// ----------------------------- Old 12 V Logicgate for DRV8220DSGR ----------------------------- 

// Logicgate for the valves
// nSleep = 0; IN1 = X; IN2 = X; OUT1 = Hi-Z; OUT2 = Hi-Z;     Description: Low power mode
// nSleep = 1; IN1 = 0; IN2 = 0; OUT1 = Hi-Z; OUT2 = Hi-Z;     Coast 
// nSleep = 1; IN1 = 0; IN2 = 1; OUT1 = L; OUT2 = H;           Reverse (Out2-->Out1)
// nSleep = 1; IN1 = 1; IN2 = 0; OUT1 = H; OUT2 = L;           Forward (Out1-->Out2)
// nSleep = 1; IN1 = 1; IN2 = 1; OUT1 = L; OUT2 = L;           Brake (Low-Side slow decay)


// void Valves::setup()
// {
//     pinMode(nSleep, OUTPUT);
//     pinMode(IN1, OUTPUT);
//     pinMode(IN2, OUTPUT);
// }

// void Valves::LowPowerMode()
// {
//     digitalWrite(nSleep, LOW);
//     digitalWrite(IN1, LOW);
//     digitalWrite(IN2, LOW);
// }

// void Valves::reverse()
// {
//     digitalWrite(nSleep, HIGH);
//     digitalWrite(IN1, LOW);
//     digitalWrite(IN2, HIGH);
// }

// void Valves::forward()
// {
//     digitalWrite(nSleep, HIGH);
//     digitalWrite(IN1, HIGH);
//     digitalWrite(IN2, LOW);
// }

// void Valves::brake()
// {
//     digitalWrite(nSleep, HIGH);
//     digitalWrite(IN1, HIGH);
//     digitalWrite(IN2, HIGH);
// }