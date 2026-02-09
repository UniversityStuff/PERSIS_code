#include <Arduino.h>
#include <Wire.h>
#include "IMU.h"

// ISDS
#define WE_ISDS_ADRESS 0x6B
#define WE_ISDS_DEVICE 0x0F
#define WE_ISDS_CTRL_1_XL 0x10
#define WE_ISDS_CTRL_2_G 0x11
#define WE_ISDS_CTRL_3_C 0x12
#define WE_ISDS_CTRL_6_C 0x15
#define WE_ISDS_STATUS_REG 0x1E
#define WE_ISDS_DATA_X_L 0x28
#define WE_ISDS_DATA_X_H 0x29
#define WE_ISDS_DATA_Y_L 0x2A
#define WE_ISDS_DATA_Y_H 0x2B
#define WE_ISDS_DATA_Z_L 0x2C
#define WE_ISDS_DATA_Z_H 0x2D

int device_id;

// Variables for IMU-Sensor
uint8_t reg = 0;
byte xl_x_l = 0;
byte xl_x_h = 0;
byte xl_y_l = 0;
byte xl_y_h = 0;
byte xl_z_l = 0;
byte xl_z_h = 0;
int16_t xl_x = 0;
int16_t xl_y = 0;
int16_t xl_z = 0;

void IMU::setup()
{
  Wire.begin();
  delay(1000);

  // TEST DEVICE ID of IMU:
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DEVICE);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    device_id = Wire.read();
    Serial.println(device_id, HEX);
  }

  // Set CTRL6_C register
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_CTRL_6_C);
  Wire.write(0x08); //<-- hier einfügen
  Wire.endTransmission();

  // //Set CTRL1_XL register
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_CTRL_1_XL);
  Wire.write(0x34);
  Wire.endTransmission();

  // //Set CTRL1_XL register
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_CTRL_3_C);
  Wire.write(0x44);
  Wire.endTransmission();

  // Read CTRL6_C register
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_STATUS_REG);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    reg = Wire.read();
    Serial.println("status_reg:");
    Serial.println(reg, BIN);
  }
}

void IMU::collectData()
{
  // Check if new data is available
  //  Wire.beginTransmission(WE_ISDS_ADRESS);
  //  Wire.write(WE_ISDS_STATUS_REG);
  //  Wire.endTransmission();
  //  Wire.requestFrom(WE_ISDS_ADRESS,1);
  //  while(Wire.available())
  //  {
  //    reg=Wire.read();
  //  }

  // WE_ISDS: DATA
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DATA_X_L);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    xl_x_l = Wire.read();
  }
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DATA_X_H);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    xl_x_h = Wire.read();
  }
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DATA_Y_L);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    xl_y_l = Wire.read();
  }
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DATA_Y_H);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    xl_y_h = Wire.read();
  }
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DATA_Z_L);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    xl_z_l = Wire.read();
  }
  Wire.beginTransmission(WE_ISDS_ADRESS);
  Wire.write(WE_ISDS_DATA_Z_H);
  Wire.endTransmission();
  Wire.requestFrom(WE_ISDS_ADRESS, 1);
  while (Wire.available())
  {
    xl_z_h = Wire.read();
  }

  // Calculation
  xl_x = (int16_t)((xl_x_h << 8) | xl_x_l) * 0.488;
  xl_y = (int16_t)((xl_y_h << 8) | xl_y_l) * 0.488;
  xl_z = (int16_t)((xl_z_h << 8) | xl_z_l) * 0.488;

  // Serial.print("Accel. in x: ");
  // Serial.println(xl_x);
  // Serial.print("Accel. in y: ");
  // Serial.println(xl_y);
  // Serial.print("Accel. in z: ");
  // Serial.println(xl_z);
}

int16_t IMU::getXAccel()
{
  return xl_x;
}

int16_t IMU::getYAccel()
{
  return xl_y;
}

int16_t IMU::getZAccel()
{
  return xl_z;
}