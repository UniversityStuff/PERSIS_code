#include <Arduino.h>
#include <TMCStepper.h> // TMCstepper - https://github.com/teemuatlut/TMCStepper
#include "motors/MotorSerial2.h"
#include "MotorSerial2.h"

#define EN_PIN 1            // Enable - PURPLE
#define DIR_PIN 3           // Direction - WHITE
#define STEP_PIN 2          // Step - ORANGE
#define DRIVER_ADDRESS 0b00 // TMC2209 Driver address according to MS1 and MS2
#define R_SENSE 0.11f       // SilentStepStick series use 0.11 ...and so does my fysetc TMC2209 (?)
#define SERIAL_PORT_2 Serial2
#define SERIAL_PORT_3 Serial3
#define SERIAL_PORT_4 Serial4
#define SERIAL_PORT_5 Serial5
#define SERIAL_PORT_6 Serial6

TMC2209Stepper TMCdriver2(&SERIAL_PORT_2, R_SENSE, DRIVER_ADDRESS); // Create TMC driver
TMC2209Stepper TMCdriver3(&SERIAL_PORT_3, R_SENSE, DRIVER_ADDRESS); // Create TMC driver
TMC2209Stepper TMCdriver4(&SERIAL_PORT_4, R_SENSE, DRIVER_ADDRESS); // Create TMC driver
TMC2209Stepper TMCdriver5(&SERIAL_PORT_5, R_SENSE, DRIVER_ADDRESS); // Create TMC driver
TMC2209Stepper TMCdriver6(&SERIAL_PORT_6, R_SENSE, DRIVER_ADDRESS); // Create TMC driver

int accel;
long maxSpeed;
long minSpeed;
int speedChangeDelay;
int uSteps = 16;
bool dir = false;

long MotorSerial2::RPM2VACTUAL(float RPM, float fullstep_angle, int step_resolution)
{
  long VACTUAL;
  float uSteps_per_revolution;
  float t = 1.398101;

  uSteps_per_revolution = (float)(360 / fullstep_angle) * step_resolution;
  VACTUAL = (RPM / 60) * uSteps_per_revolution * t;

  return VACTUAL;
}

long MotorSerial2::mmmin2VACTUAL(float mmmin, float fullstep_angle, int step_resolution)
{
  long VACTUAL;
  float RPM;
  float uSteps_per_revolution;
  float t = 1.398101;

  RPM = mmmin / 0.3048;
  uSteps_per_revolution = (float)(360 / fullstep_angle) * step_resolution;
  VACTUAL = (RPM / 60) * uSteps_per_revolution * t;

  return VACTUAL;
}

//== Setup ===============================================================================

void MotorSerial2::motor_setup()
{

  Serial2.begin(115200);
  Serial3.begin(115200);
  Serial4.begin(115200);
  Serial5.begin(115200);
  Serial6.begin(115200);

  delay(500);
  TMCdriver2.beginSerial(115200); // Initialize UART
  TMCdriver3.beginSerial(115200); // Initialize UART
  TMCdriver4.beginSerial(115200); // Initialize UART
  TMCdriver5.beginSerial(115200); // Initialize UART
  TMCdriver6.beginSerial(115200); // Initialize UART

  // pinMode(EN_PIN, OUTPUT); // Set pinmodes
  // pinMode(STEP_PIN, OUTPUT);
  // pinMode(DIR_PIN, OUTPUT);
  // digitalWrite(EN_PIN, HIGH);         // Enable TMC2209 board

  TMCdriver2.begin(); // UART: Init SW UART (if selected) with default 115200 baudrate
  TMCdriver3.begin(); // UART: Init SW UART (if selected) with default 115200 baudrate
  TMCdriver4.begin(); // UART: Init SW UART (if selected) with default 115200 baudrate
  TMCdriver5.begin(); // UART: Init SW UART (if selected) with default 115200 baudrate
  TMCdriver6.begin(); // UART: Init SW UART (if selected) with default 115200 baudrate

  TMCdriver2.toff(4); // Enables driver in software
  TMCdriver3.toff(4); // Enables driver in software
  TMCdriver4.toff(4); // Enables driver in software
  TMCdriver5.toff(4); // Enables driver in software
  TMCdriver6.toff(4); // Enables driver in software

  TMCdriver2.rms_current(1200); // Set motor RMS current
  TMCdriver3.rms_current(1200); // Set motor RMS current
  TMCdriver4.rms_current(1200);
  TMCdriver5.rms_current(1200);
  TMCdriver6.rms_current(1200);

  TMCdriver2.microsteps(uSteps); // Set microsteps
  TMCdriver3.microsteps(uSteps); // Set microsteps
  TMCdriver4.microsteps(uSteps); // Set microsteps
  TMCdriver5.microsteps(uSteps); // Set microsteps
  TMCdriver6.microsteps(uSteps); // Set microsteps

  TMCdriver2.en_spreadCycle(true);
  TMCdriver3.en_spreadCycle(true);
  TMCdriver4.en_spreadCycle(true);
  TMCdriver5.en_spreadCycle(true);
  TMCdriver6.en_spreadCycle(true);

  TMCdriver2.pwm_autoscale(true); // Needed for stealthChop
  TMCdriver3.pwm_autoscale(true); // Needed for stealthChop
  TMCdriver4.pwm_autoscale(true); // Needed for stealthChop
  TMCdriver5.pwm_autoscale(true); // Needed for stealthChop
  TMCdriver6.pwm_autoscale(true); // Needed for stealthChop

  Serial.println("Setup fertig");
}

//== Loop =================================================================================
// Positive Numbers drive down.
void MotorSerial2::motor_loop(float speed1, float speed2, float speed3, float speed4, float speed5)
{
  maxSpeed = 1193; // Maximum speed to be reached

  // Motor 4 is set wrong
  // Motor 5 is the pancake motor
  speed4 = speed4 * -1;
  speed5 = speed5 * -1;

  TMCdriver2.VACTUAL(mmmin2VACTUAL(speed1, 1.8, uSteps));
  TMCdriver3.VACTUAL(mmmin2VACTUAL(speed2, 1.8, uSteps));
  TMCdriver4.VACTUAL(mmmin2VACTUAL(speed3, 1.8, uSteps));
  TMCdriver5.VACTUAL(mmmin2VACTUAL(speed4, 1.8, uSteps));
  TMCdriver6.VACTUAL(RPM2VACTUAL(speed5, 1.8, uSteps));
}
