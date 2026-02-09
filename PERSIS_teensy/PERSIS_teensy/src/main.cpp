#include <Arduino.h>
#include <SPI.h>
#include "sensors/pressure.h"
#include "comm/comm_RSXM_UART.h"
#include "sensors/IMU.h"
#include "sensors/PT_Temp.h"
#include "sensors/tof.h"
#include "motors/MotorSerial2.h"
#include "camera/thermal_cam_lib.h"
#include "camera/runcam_digital.h"
#include "helper/SdWriter.h"
#include "leds/UVLed.h"
// #include "leds/Led.h"
#include "valves/valves.h"
#include "helper/lib/Watchdog_t4.h"
#include "sensors/PT_TEMP_SPI.h"

byte state = 0;
byte signal_SODS = 0;
byte signal_SOE = 0;
byte signal_LO = 0;
byte flight_Mode = 0;

// Time for frequency check
uint32_t collectAndSendDataTime = 0;
uint32_t thermalTime = 0;
uint32_t uvLedTime = 0;
uint32_t collectAndSendTempDataTime = 0;
byte uvLedValue = 0; // Value for the UV Led
bool irCamValidImmage = false;
byte tofDeactivated = 0;

// Experiment time for the timing of the components
uint32_t timeSynch = 0;



// MotorSpeeds
float motorSpeed1 = 0;
float motorSpeed2 = 0;
float motorSpeed3 = 0;
float motorSpeed4 = 0;
float motorSpeed5 = 0;

Pressure pressureSensor;
Comm_RSXM_UART comm_rxsm_uart;
IMU imu;
PT_TEMP temp;
// PT_TEMP_SPI temp;
TOF tof;
MotorSerial2 motors;
Thermal_cam_lib thermal;
Runcam_digital runcam;
SdWriter sdWriter;
UVLed uvLed;
Valves valves;
WDT_T4<WDT2> watchdog_bello; // Create a good boy

// Definiton of functions
bool checkFrequency(uint32_t lastTime, uint32_t frequency);
int collectAndSendData();
int collectAndSendTempData();
int handleIncomingMessage(returnData incomingMessage);
byte calculateState();
void restartTeensy();
void sendTempColumn();

int setup_counter = 0;
// Callback function for the watchdog
void myCallback()
{
    Serial.println("Resetting Teensy");

    Serial.println("Setup counter: ");
    Serial.println(setup_counter);
    sdWriter.writeData("Reset", setup_counter);
    if (setup_counter == 8)
    {
        sdWriter.deactivateTof();
    }
    restartTeensy();
}

void setup()
{
    Serial.begin(115200);
    Serial.println("Setup started");

    // Leds (Leds first, because the UVLed is getting quite hot...)
    uvLed.setup();
    uvLed.setUVLed(0);
    Serial.println("UVLed setup done");
    setup_counter = 1;

    // Watchdog
    WDT_timings_t config;
    config.window = 10;  /* in seconds, 32ms to 522.232s, must be smaller than timeout */
    config.timeout = 20; /* in seconds, 32ms to 522.232s */
    config.callback = myCallback;
    watchdog_bello.begin(config);
    setup_counter = 3;

    // // Helper
    sdWriter.setup();
    Serial.println("SDWriter setup done");
    setup_counter = 4;

    // // Communication
    comm_rxsm_uart.setup();
    comm_rxsm_uart.sendData(0, 100, 0, 0, 0, 0, 0, 0, 0, 0);
    Serial.println("Comm setup done");
    setup_counter = 5;

    // // Sensors
    pressureSensor.setup();
    Serial.println("Pressure setup done");
    setup_counter = 6;
    imu.setup();
    Serial.println("IMU setup done");
    setup_counter = 7;
    temp.setup();
    Serial.println("Temp setup done");
    setup_counter = 8;
    tofDeactivated = sdWriter.getTofStatus();
    tof.setup(tofDeactivated);
    Serial.println("TOF setup done");
    setup_counter = 9;

    // // Motors
    motors.motor_setup();
    Serial.println("Motors setup done");

    // // // Cameras
    thermal.setup();
    Serial.println("Thermal setup done");
    setup_counter = 10;
    runcam.setup();
    Serial.println("Runcam setup done");
    setup_counter = 11;

    // // Valves
    valves.setup();
    Serial.println("Valves setup done");

    // Ports for the Signals from the RXSM Modue (SODS, SOE, LO)
    pinMode(41, INPUT);
    pinMode(40, INPUT);
    pinMode(30, INPUT);
    Serial.println("ALL Setup done");
}

void loop()
{
    // ---------------------------------------------- State Machine ----------------------------------------------
    calculateState();
    if (signal_SODS == 1)
    {
        sdWriter.writeData("", "");
        sdWriter.writeData("State", state);
        sdWriter.writeData("Time", millis());
    }

    //---------------------------------------------- Data Recive ----------------------------------------------
    // Recive data from the RXSM and act on it
    returnData incomingMessage = comm_rxsm_uart.handleIncomingMessage(state);

    if (incomingMessage.id != 0)
    {
        handleIncomingMessage(incomingMessage);
    }

    // ---------------------------------------------- Data Collection ----------------------------------------------
    if (checkFrequency(collectAndSendDataTime, 100))
    {
        collectAndSendDataTime = millis();
        collectAndSendData();
    }

    if (checkFrequency(collectAndSendTempDataTime, 500))
    {

        collectAndSendTempDataTime = millis();
        collectAndSendTempData();
    }
    if (checkFrequency(thermalTime, 1000))
    {
        thermalTime = millis();
        String immage = thermal.getImmage();

        if (immage != "")
        {
            irCamValidImmage = true;
        }
        else
        {
            irCamValidImmage = false;
        }
        Serial.println("Thermal Image: ");
        Serial.println(immage);

        if (signal_SODS == 1)
        {
            sdWriter.writeData("Thermal", immage);
        }
    }

    // ---------------------------------------------- Temporary ----------------------------------------------

    // ---------------------------------------------- Working ----------------------------------------------

    if (state > 10) // Check if the flight mode is active
    {
        if (state == 13 || timeSynch > 0)
        { // SODS = 1, LO = 1, SOE = 1

            if (timeSynch == 0)
            {
                timeSynch = millis();
            }

            u_int32_t experimentTime = millis() - timeSynch;

            Serial.println("Experiment Time: ");
            Serial.println(experimentTime);

            // ----------------- Open Valves -----------------
            if (experimentTime > 0 && experimentTime < 70000)
            {
                valves.open();
            }
            else
            {
                valves.close();
            }

            // ----------------- Turn UV LEDs on -----------------
            if (experimentTime > 15000 && experimentTime < 70000)
            {
                uvLed.setUVLed(130);
            }
            else if (experimentTime > 70000 && experimentTime < 130000)
            {
                uvLed.setUVLed(75);
            }
            else
            {
                uvLed.setUVLed(0);
            }

            // ----------------- Time for Motors On  -----------------
            if (experimentTime > 0 && experimentTime < 15000)
            {
                // RICHTIG!!!
                motors.motor_loop(-31.5, -31.5, -44.7, -44.7, 0);
            }
            else if (experimentTime > 15000 && experimentTime < 70000)
            {
                motors.motor_loop(-9.82, -9.82, -11.494, -11.494, 60);
            }
            else
            {
                // Stop all motors.
                motors.motor_loop(0, 0, 0, 0, 0);
            }
        }
    }
    // Feed the watchdog
    watchdog_bello.feed();
}

bool checkFrequency(uint32_t lastTime, uint32_t frequency)
{
    if (millis() - lastTime > frequency)
    {
        return true;
    }
    return false;
}

byte calculateState()
{

    if (signal_SODS == 0)
    {
        signal_SODS = !digitalRead(41);
        if (signal_SODS == 1)
        {
            for (int i = 0; i < 2; i++)
            {
                delay(150);
                signal_SODS = !digitalRead(41);
                if (signal_SODS == 0)
                {
                    return 0;
                }
            }
        }
    }
    else
    {
        signal_SODS = !digitalRead(41);
    }

    if (signal_LO == 0)
    {
        signal_LO = !digitalRead(30);
        if (signal_LO == 1)
        {
            for (int i = 0; i < 2; i++)
            {
                delay(150);
                signal_LO = !digitalRead(30);
                if (signal_LO == 0)
                {
                    return 0;
                }
            }
        }
    }
    else
    {
        signal_LO = !digitalRead(30);
    }

    if (signal_SOE == 0)
    {
        signal_SOE = !digitalRead(40);
        if (signal_SOE == 1)
        {
            for (int i = 0; i < 2; i++)
            {
                delay(150);
                signal_SOE = !digitalRead(40);
                if (signal_SOE == 0)
                {
                    return 0;
                }
            }
        }
    }
    else
    {
        signal_SOE = !digitalRead(40);
    }

    flight_Mode = sdWriter.getFlightMode();

    if (signal_SODS == 0 && signal_LO == 0 && signal_SOE == 0)
    {
        state = 0;
    }
    else if (signal_SODS == 1 && signal_LO == 0 && signal_SOE == 0)
    {
        state = 1;
    }
    else if (signal_SODS == 1 && signal_LO == 1 && signal_SOE == 0)
    {
        state = 2;
    }
    else if (signal_SODS == 1 && signal_LO == 1 && signal_SOE == 1)
    {
        state = 3;
    }
    else if (signal_SODS == 0 && signal_LO == 1 && signal_SOE == 1)
    {
        state = 4; // Should not happen
    }
    else if (signal_SODS == 0 && signal_LO == 0 && signal_SOE == 1)
    {
        state = 5; // Should not happen
    }
    else if (signal_SODS == 0 && signal_LO == 1 && signal_SOE == 0)
    {
        state = 6; // Should not happen
    }
    else if (signal_SODS == 1 && signal_LO == 0 && signal_SOE == 1)
    {
        state = 7; // Should not happen
    }

    if (flight_Mode == 1)
    {
        state += 10;
    }

    return state;
}

int handleIncomingMessage(returnData incomingMessage)
{
    Serial.print("Incoming Message: ");
    Serial.println(incomingMessage.id);
    Serial.print("Data: ");
    Serial.println(incomingMessage.data);

    switch (incomingMessage.id)
    {
    case 99:
        uvLed.setUVLed(incomingMessage.data);
        break;
    case 98:
        break;
    case 97:
        sdWriter.deleteData();
        break;
    case 96:
        break;
    case 95:
        break;
    case 94:
        motorSpeed1 = incomingMessage.data;
        motors.motor_loop(motorSpeed1, motorSpeed2, motorSpeed3, motorSpeed4, motorSpeed5);
        break;
    case 93:
        motorSpeed2 = incomingMessage.data;
        motors.motor_loop(motorSpeed1, motorSpeed2, motorSpeed3, motorSpeed4, motorSpeed5);
        break;
    case 92:
        motorSpeed3 = incomingMessage.data;
        motors.motor_loop(motorSpeed1, motorSpeed2, motorSpeed3, motorSpeed4, motorSpeed5);
        break;
    case 91:
        motorSpeed4 = incomingMessage.data;
        motors.motor_loop(motorSpeed1, motorSpeed2, motorSpeed3, motorSpeed4, motorSpeed5);
        break;
    case 90:
        motorSpeed5 = incomingMessage.data;
        motors.motor_loop(motorSpeed1, motorSpeed2, motorSpeed3, motorSpeed4, motorSpeed5);
        break;
    case 89:
        uvLed.setUVLed(incomingMessage.data);
        break;
    case 88:
        valves.open();
        break;
    case 87:
        valves.close();
        break;
    case 86:
        break;
    case 85:
        break;
    case 84:
        flight_Mode = 1;
        sdWriter.setFlightMode();
        break;
    case 83:
        flight_Mode = 0;
        sdWriter.setTestMode();
        break;
    case 82:
        runcam.switchCamState();
        runcam.getResponseString();
        break;
    case 81:
        sdWriter.enableTof();
        break;
    case 80:
        restartTeensy();
        break;
    default:
    case 79:
        bool running = true;
        uint32_t time = millis();
        while (running)
        {
            if (millis() - time > 15000)
            {
                motors.motor_loop(31.5, 31.5, 44.7, 44.7, 0);
            }
            else if (millis() - time > 70000)
            {
                motors.motor_loop(9.82, 9.82, 11.494, 11.494, -60);
            }
            else
            {
                motors.motor_loop(0, 0, 0, 0, 0);
                running = false;
            }
        }

        break;
    }
    return 0;
    // ### Data for uplink
    // # | Data id | Description               |
    // # |---------|---------------------------|
    // # | 99      | Lights                    |
    // # | 98      | Check sensors             |
    // # | 97      | Delete Data on teensy     |
    // # | 96      | Get infrared camera image |
    // # | 95      | Reset I2C sensors         |
    // # | 94      | Motor 1 Speed             |
    // # | 93      | Motor 2  Speed            |
    // # | 92      | Motor 3 Speed             |
    // # | 91      | Motor 4 Speed             |
    // # | 90      | Motor 5 Speed             |
    // # | 89      | UV LED                    |
    // # | 88      | Open Valves               |
    // # | 87      | Close Valves              |
    // # | 86      | Valve 3                   |
    // # | 85      | Valve 4                   |
    // # | 84      | Set Flight Mode           |
    // # | 83      | Set Test Mode             |
    // # | 82      | Change Digital Cam        |
    // # | 81      | Enable TOF                |
    // # | 80      | Restart Teensy            |
    // # | 79      | ReturnToDefault           |
}

int collectAndSendData()
{
    int16_t null = 0;
    uint32_t mytime = millis();

    pressureSensor.collectData();
    imu.collectData();
    tof.collectData(tofDeactivated);
    comm_rxsm_uart.sendData(state, 8, pressureSensor.getPressure(), 10, imu.getXAccel(), 11, imu.getYAccel(), 12, imu.getZAccel(), mytime);
    comm_rxsm_uart.sendData(state, 1, tof.getDistance(), null, null, null, null, null, null, mytime);
    if (signal_SODS == 1)
    {
        // Save data to SD card
        sdWriter.writeData("Pressure", String(pressureSensor.getPressure()));
        sdWriter.writeData("XAccel", String(imu.getXAccel()));
        sdWriter.writeData("YAccel", String(imu.getYAccel()));
        sdWriter.writeData("ZAccel", String(imu.getZAccel()));
        sdWriter.writeData("Distance", String(tof.getDistance()));
        sdWriter.writeData("Time", String(mytime));
    }

    return 0;
}

int collectAndSendTempData()
{
    int16_t null = 0;
    uint32_t mytime = millis();
    temp.collectData();
    comm_rxsm_uart.sendData(state, 2, temp.getTemp1(), 3, temp.getTemp2(), 4, temp.getTemp3(), 5, temp.getTemp4(), mytime);
    comm_rxsm_uart.sendData(state, 6, temp.getTemp5(), 7, temp.getTemp6(), 13, irCamValidImmage, null, null, mytime);

    if (signal_SODS == 1)
    {
        // Save data to SD card
        sdWriter.writeData("Temp1", String(temp.getTemp1()));
        sdWriter.writeData("Temp2", String(temp.getTemp2()));
        sdWriter.writeData("Temp3", String(temp.getTemp3()));
        sdWriter.writeData("Temp4", String(temp.getTemp4()));
        sdWriter.writeData("Temp5", String(temp.getTemp5()));
        sdWriter.writeData("Temp6", String(temp.getTemp6()));
        sdWriter.writeData("Time", String(mytime));
    }
    return 0;
}

void sendTempColumn()
{
    uint32_t mytime = millis();
    for (int i = 20; i < 60; i += 4)
    {
        u_int16_t value1 = thermal.getTemp(i);
        u_int16_t value2 = thermal.getTemp(i + 1);
        u_int16_t value3 = thermal.getTemp(i + 2);
        u_int16_t value4 = thermal.getTemp(i + 3);

        comm_rxsm_uart.sendData(state, i + 18, value1, i + 19, value2, i + 20, value3, i + 21, value4, mytime);
    }
}

void restartTeensy()
{
    Serial.println("Restarting Teensy");

    // THIS IS HORRIBLE, BUT IT WORKS
    WDT_T4<WDT3> bad_dog;
    WDT_timings_t config;
    config.window = 5;
    config.timeout = 10;
    config.callback = myCallback;
    bad_dog.begin(config);
    bad_dog.feed();
}

// ### Data for downlink
// The data id matches the following table:
// | Data id | Description |
// |---------|--------------------------------------|
// | 1 | Distance between nozzle and printing bed |
// | 2 | Temperature of extrudate 1 |
// | 3 | Temperature of extrudate 2 |
// | 4 | Temperature of UV-LEDs 1 |
// | 5 | Temperature of UV-LEDs 2 |
// | 6 | Temperature of resin cartriges 1 |
// | 7 | Temperature of resin cartriges 2 |
// | 8 | Ambient pressure |
// | 10 | Ambient acceleration X |
// | 11 | Ambient acceleration Y |
// | 12 | Ambient acceleration Z |
// | 13 | IR-Cam good image |
// | 19 | UV Column Value 1 |
// | 20 | UV Column Value 2 |
// | 21 | UV Column Value 3 |
// | 22 | UV Column Value 4 |
// | 23 | UV Column Value 5 |
// | 24 | UV Column Value 6 |
// | 25 | UV Column Value 7 |
// | 26 | UV Column Value 8 |
// | 27 | UV Column Value 9 |
// | 28 | UV Column Value 10 |
// | 29 | UV Column Value 11 |
// | 30 | UV Column Value 12 |
// | 31 | UV Column Value 13 |
// | 32 | UV Column Value 14 |
// | 33 | UV Column Value 15 |
// | 34 | UV Column Value 16 |
// | 35 | UV Column Value 17 |
// | 36 | UV Column Value 18 |
// | 37 | UV Column Value 19 |
// | 38 | UV Column Value 20 |
// | 39 | UV Column Value 21 |
// | 40 | UV Column Value 22 |
// | 41 | UV Column Value 23 |
// | 42 | UV Column Value 24 |
// | 43 | UV Column Value 25 |
// | 44 | UV Column Value 26 |
// | 45 | UV Column Value 27 |
// | 46 | UV Column Value 28 |
// | 47 | UV Column Value 29 |
// | 48 | UV Column Value 30 |
// | 49 | UV Column Value 31 |
// | 50 | UV Column Value 32 |
// | 51 | UV Column Value 33 |
// | 52 | UV Column Value 34 |
// | 53 | UV Column Value 35 |
// | 54 | UV Column Value 36 |
// | 55 | UV Column Value 37 |
// | 56 | UV Column Value 38 |
// | 57 | UV Column Value 39 |
// | 58 | UV Column Value 40 |
// | 59 | UV Column Value 41 |
// | 60 | UV Column Value 42 |
// | 61 | UV Column Value 43 |
// | 62 | UV Column Value 44 |
// | 63 | UV Column Value 45 |
// | 64 | UV Column Value 46 |
// | 65 | UV Column Value 47 |
// | 66 | UV Column Value 48 |
// | 67 | UV Column Value 49 |
// | 68 | UV Column Value 50 |
// | 69 | UV Column Value 51 |
// | 70 | UV Column Value 52 |
// | 71 | UV Column Value 53 |
// | 72 | UV Column Value 54 |
// | 73 | UV Column Value 55 |
// | 74 | UV Column Value 56 |
// | 75 | UV Column Value 57 |
// | 76 | UV Column Value 58 |
// | 77 | UV Column Value 59 |
// | 78 | UV Column Value 60 |
// | 79 | UV Column Value 61 |
// | 80 | UV Column Value 62 |
// | 81 | UV Column Value 63 |
// | 82 | UV Column Value 64 |
// | 83 | UV Column Value 65 |
// | 84 | UV Column Value 66 |
// | 85 | UV Column Value 67 |
// | 86 | UV Column Value 68 |
// | 87 | UV Column Value 69 |
// | 88 | UV Column Value 70 |
// | 89 | UV Column Value 71 |
// | 90 | UV Column Value 72 |
// | 91 | UV Column Value 73 |
// | 92 | UV Column Value 74 |
// | 93 | UV Column Value 75 |
// | 94 | UV Column Value 76 |
// | 95 | UV Column Value 77 |
// | 96 | UV Column Value 78 |
// | 97 | UV Column Value 79 |
// | 98 | UV Column Value 80 |
// | 100 | New Iteration |