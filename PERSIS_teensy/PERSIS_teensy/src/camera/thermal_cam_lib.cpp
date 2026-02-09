#include <Arduino.h>
#include "thermal_cam_lib.h"
#include "lib/Lib1/LeptonFLiR.h"

LeptonFLiR flirController;

void Thermal_cam_lib::setup()
{
    Serial.begin(115200);
    Wire.begin();
    // Wire.setClock(400000);
    SPI.begin();
    flirController.init(LeptonFLiR_ImageStorageMode_80x60_16bpp, LeptonFLiR_TemperatureMode_Kelvin);
    flirController.sys_setTelemetryEnabled(true);
    Serial.println("Setup complete");
}

String Thermal_cam_lib::getImmage()
{
    if (flirController.readNextFrame())
    {
        Serial.println("Got image!");
        String imageData=flirController.getImageDataJulian();
        return imageData;
    }
    else
    {
        Serial.println("Failed to read frame");
        Serial.print("Last I2C Error: ");
        Serial.println(flirController.getLastI2CError());
        return "";
    }
    
}

uint16_t Thermal_cam_lib::getTemp(int i)
{
    return flirController.SINGLE_COLUMN[i];
}