#include <SPI.h>
#include <SD.h>
#include "SdWriter.h"

const int chipSelect = BUILTIN_SDCARD;

File dataFile;

void SdWriter::setup()
{
    Serial.print("Initializing SD card...");

    if (!SD.begin(chipSelect))
    {
        Serial.println("initialization failed!");
        return;
    }
    Serial.println("initialization done.");

    // open the file. We do this for performance reasons, as opening the file every time we write to it is slow.
    dataFile = SD.open("datalog.txt", FILE_WRITE);
}

void SdWriter::setFlightMode()
{
    File flightFile = SD.open("flightMode.txt", FILE_WRITE);
    if (flightFile)
    {
        flightFile.println("Flight mode activated");
        flightFile.close();
    }
    else
    {
        Serial.println("Error creating flightMode.txt");
    }
}

void SdWriter::setTestMode()
{
    if (SD.exists("flightMode.txt"))
    {
        SD.remove("flightMode.txt");
    }
}

byte SdWriter::getFlightMode()
{
    if (SD.exists("flightMode.txt"))
    {
        return 1; // Flight mode is active
    }
    else
    {
        return 0; // Flight mode is not active
    }
}

void SdWriter::deactivateTof(){
    File tofFile = SD.open("tof.txt", FILE_WRITE);
    if(tofFile){
        tofFile.println("TOF deactivated");
        tofFile.close();
    } else {
        Serial.println("Error creating tof.txt");
    }
}

byte SdWriter::getTofStatus(){
    if(SD.exists("tof.txt")){
        return 1; // TOF is deactivated
    } else {
        return 0; // TOF is not deactivated
    }
}

void SdWriter::enableTof(){
    if(SD.exists("tof.txt")){
        SD.remove("tof.txt");
    }
}

void SdWriter::writeData(String key, byte value)
{
    // if the file is available, write to it:
    if (dataFile)
    {
        dataFile.print(key);
        dataFile.print(": ");
        dataFile.println(value);
        dataFile.flush();
    }
    // if the file isn't open, pop up an error:
    else
    {
        Serial.println("error opening datalog.txt");
    }
}

void SdWriter::deleteData()
{
    if (SD.exists("datalog.txt"))
    {
        SD.remove("datalog.txt");
    }
}

void SdWriter::writeData(String key, String value)
{
    // if the file is available, write to it:
    if (dataFile)
    {
        dataFile.print(key);
        dataFile.print(": ");
        dataFile.println(value);
        dataFile.flush();
    }
    // if the file isn't open, pop up an error:
    else
    {
        dataFile = SD.open("datalog.txt", FILE_WRITE);
        Serial.println("error opening datalog.txt");
    }
}

void SdWriter::closeFile()
{
    dataFile.close();
}