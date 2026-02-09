#include <Arduino.h>
#include <Wire.h>
#include <vl53l4cd_class.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include <stdlib.h>
#include "ToF.h"
#include "helper/SdWriter.h"

#define DEV_I2C Wire
#define SerialPort Serial

#ifndef LED_BUILTIN
#define LED_BUILTIN 13
#endif
#define LedPin LED_BUILTIN

VL53L4CD_Result_t results;

// Components.
VL53L4CD sensor_vl53l4cd_sat(&DEV_I2C, A14);

// TODO:  https://forum.pjrc.com/index.php?threads/teensy-4-0-i2c-scanner.70999/
// Implement the scanner to find out the address of the sensor.

void TOF::setup(byte tofStatus)
{

    // Check if the TOF sensor is deactivated
    if (tofStatus == 1)
    {
        results.distance_mm = 0;
        return;
    }
    // Led.
    pinMode(LedPin, OUTPUT);

    // Initialize serial for output.
    SerialPort.begin(115200);

    // Initialize I2C bus.
    DEV_I2C.begin();

    // Configure VL53L4CD satellite component.
    sensor_vl53l4cd_sat.begin();

    // Switch off VL53L4CD satellite component.
    sensor_vl53l4cd_sat.VL53L4CD_Off();

    // Initialize VL53L4CD satellite component.
    sensor_vl53l4cd_sat.InitSensor();

    // Program the highest possible TimingBudget, without enabling the
    // low power mode. This should give the best accuracy
    sensor_vl53l4cd_sat.VL53L4CD_SetRangeTiming(200, 0);

    // Start Measurements
    sensor_vl53l4cd_sat.VL53L4CD_StartRanging();

    // Trun of the LED
    digitalWrite(LedPin, LOW);
}

void TOF::collectData(byte tofStatus)
{
        // Check if the TOF sensor is deactivated
        if (tofStatus == 1)
        {
            results.distance_mm = 0;
            return;
        }

    uint8_t NewDataReady = 0;
    uint8_t status;
    char report[64];

    do
    {
        status = sensor_vl53l4cd_sat.VL53L4CD_CheckForDataReady(&NewDataReady);
    } while (!NewDataReady);

    // Led on
    digitalWrite(LedPin, HIGH);

    if ((!status) && (NewDataReady != 0))
    {
        // (Mandatory) Clear HW interrupt to restart measurements
        sensor_vl53l4cd_sat.VL53L4CD_ClearInterrupt();

        // Read measured distance. RangeStatus = 0 means valid data
        sensor_vl53l4cd_sat.VL53L4CD_GetResult(&results);
    }

    // Led off
    digitalWrite(LedPin, LOW);
}

uint16_t TOF::getDistance()
{
    return results.distance_mm;
}