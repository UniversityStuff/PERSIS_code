#include <Arduino.h>
#include "PT_TEMP_SPI.h"
#include "SPI.h"

#define RTD_REGISTER_MSB 0x01
#define RTD_REGISTER_LSB 0x02
#define RREF 4300.0
#define RNOMINAL 1000.0

const uint8_t nTEMP=6;
const uint8_t TEMP_CS[nTEMP]={2,3,4,5,6,9};
int16_t TEMP[nTEMP]={0,0,0,0,0,0};

void PT_TEMP_SPI::setup()
{
    SPI1.setMISO(39);
    SPI1.beginTransaction(SPISettings(10000000, MSBFIRST, SPI_MODE1));
    for(int i=0;i<=(nTEMP-1);i++)
    {
        pinMode(TEMP_CS[i],OUTPUT);
        digitalWrite(TEMP_CS[i],HIGH);
    }
}

void PT_TEMP_SPI::collectData()
{
    Serial.println("Collecting Data\n");
    for(int i=0;i<=(nTEMP-1);i++)
    {
        uint16_t receive[2]={0,0};
        uint16_t ADC_val=0;
        Serial.println("Reading Temp\n");
        digitalWrite(TEMP_CS[i],LOW);
        receive[0]=SPI1.transfer(RTD_REGISTER_MSB);
        Serial.println("SPI1.transfer()\n");
        receive[1]=SPI1.transfer(RTD_REGISTER_LSB);
        digitalWrite(TEMP_CS[i],HIGH);
        Serial.println("Data Read\n");

        ADC_val=(receive[0]<<7)|(receive[1]>>1);
        TEMP[i]=(int16_t)((ADC_val/32)-256)*100;
    }
    Serial.println("Data Collected\n");
}

int16_t PT_TEMP_SPI::getTemp1()
{
    Serial.println("GetTesmp");
    return TEMP[0];
}

int16_t PT_TEMP_SPI::getTemp2()
{
    return TEMP[1];
}

int16_t PT_TEMP_SPI::getTemp3()
{
    return TEMP[2];
}

int16_t PT_TEMP_SPI::getTemp4()
{
    return TEMP[3];
}

int16_t PT_TEMP_SPI::getTemp5()
{
    return TEMP[4];
}

int16_t PT_TEMP_SPI::getTemp6()
{
    return TEMP[5];
}