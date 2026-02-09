#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MAX31865.h>
#include "PT_TEMP.h"

Adafruit_MAX31865 th1 = Adafruit_MAX31865(2, &SPI1);
Adafruit_MAX31865 th2 = Adafruit_MAX31865(3, &SPI1);
Adafruit_MAX31865 th3 = Adafruit_MAX31865(4, &SPI1);
Adafruit_MAX31865 th4 = Adafruit_MAX31865(5, &SPI1);
Adafruit_MAX31865 th5 = Adafruit_MAX31865(6, &SPI1);
Adafruit_MAX31865 th6 = Adafruit_MAX31865(9, &SPI1);


#define RREF 4300.0
#define RNOMINAL 1000.0

int16_t temp1;
int16_t temp2;
int16_t temp3;
int16_t temp4;
int16_t temp5;
int16_t temp6;

void PT_TEMP::setup()
{ 
  SPI1.setMISO(39);
  SPI1.setMOSI(26);

  th1.begin(MAX31865_2WIRE);
  th2.begin(MAX31865_2WIRE);
  th3.begin(MAX31865_2WIRE);
  th4.begin(MAX31865_2WIRE);
  th5.begin(MAX31865_2WIRE);
  th6.begin(MAX31865_2WIRE);

  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(9, OUTPUT);

  digitalWrite(2, HIGH);
  digitalWrite(3, HIGH);
  digitalWrite(4, HIGH);
  digitalWrite(5, HIGH);
  digitalWrite(6, HIGH);
  digitalWrite(9, HIGH);

}

void PT_TEMP::collectData()
{

  digitalWrite(2, LOW);
  temp1 = (int16_t)(th1.temperature(RNOMINAL, RREF)*100);
  digitalWrite(2, HIGH);

  digitalWrite(3, LOW);
  temp2=(int16_t) (th2.temperature(RNOMINAL, RREF)*100);
  digitalWrite(3, HIGH);

  digitalWrite(4, LOW);
  temp3 = (int16_t)(th3.temperature(RNOMINAL, RREF)*100);
  digitalWrite(4, HIGH);

  digitalWrite(5, LOW);
  temp4 = (int16_t)(th4.temperature(RNOMINAL, RREF)*100);
  digitalWrite(5, HIGH);

  digitalWrite(6, LOW);
  temp5 = (int16_t)(th5.temperature(RNOMINAL, RREF)*100);
  digitalWrite(6, HIGH);

  digitalWrite(9, LOW);
  temp6 = (int16_t)(th6.temperature(RNOMINAL, RREF)*100);
  digitalWrite(9, HIGH);

  // Check and print any faults
  uint8_t fault = th1.readFault();

  if (fault)
  {
    Serial.print("Fault 0x");
    Serial.println(fault, HEX);
    if (fault & MAX31865_FAULT_HIGHTHRESH)
    {
      Serial.println("RTD High Threshold");
    }
    if (fault & MAX31865_FAULT_LOWTHRESH)
    {
      Serial.println("RTD Low Threshold");
    }
    if (fault & MAX31865_FAULT_REFINLOW)
    {
      Serial.println("REFIN- > 0.85 x Bias");
    }
    if (fault & MAX31865_FAULT_REFINHIGH)
    {
      Serial.println("REFIN- < 0.85 x Bias - FORCE- open");
    }
    if (fault & MAX31865_FAULT_RTDINLOW)
    {
      Serial.println("RTDIN- < 0.85 x Bias - FORCE- open");
    }
    if (fault & MAX31865_FAULT_OVUV)
    {
      Serial.println("Under/Over voltage");
    }
    th1.clearFault();
  }
}

int16_t PT_TEMP::getTemp1()
{
  return temp1;
}

int16_t PT_TEMP::getTemp2()
{
  return temp2;
}

int16_t PT_TEMP::getTemp3()
{
  return temp3;
}

int16_t PT_TEMP::getTemp4()
{
  return temp4;
}

int16_t PT_TEMP::getTemp5()
{
  return temp5;
}

int16_t PT_TEMP::getTemp6()
{
  return temp6;
}