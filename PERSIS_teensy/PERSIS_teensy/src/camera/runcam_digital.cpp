#include <Arduino.h>
#include "runcam_digital.h"

#define RUNCAM_BUFF_SIZE 5

byte runcam_buffer_sent[RUNCAM_BUFF_SIZE];
byte runcam_buffer_received[RUNCAM_BUFF_SIZE];
int runcam_idx = 0;

uint8_t crc8_calc(uint8_t crc, unsigned char a, uint8_t poly)
{
  crc ^= a;
  for (int ii = 0; ii < 8; ++ii)
  {
    if (crc & 0x80)
      crc = (crc << 1) ^ poly;
    else
      crc = crc << 1;
  }
  return crc;
}

uint8_t calcCrc(uint8_t *buf, uint8_t numBytes)
{
  uint8_t crc = 0;
  for (uint8_t i = 0; i < numBytes; i++)
    crc = crc8_calc(crc, *(buf + i), 0xd5);
  return crc;
}

void Runcam_digital::setup()
{
  Serial7.begin(115200);
}

void Runcam_digital::switchCamState()
{
  Serial7.begin(115200);

  runcam_buffer_sent[0] = 0xCC;
  runcam_buffer_sent[1] = 0x01;

  // Start/Stop Via Power Button
  // This is currently the only command that works
  runcam_buffer_sent[2] = 0x01;

  // Start
  // runcam_buffer_sent[2]=0x03;
  // Stop
  // runcam_buffer_sent[2]=0x04;
  runcam_buffer_sent[3] = calcCrc(runcam_buffer_sent, 3);
  Serial7.write(runcam_buffer_sent, 4);
}

void Runcam_digital::getResponseString()
{
  Serial.println("Response:");
  if (Serial7.available() > 0)
  {
    Serial.print("Message received: ");
    runcam_buffer_received[runcam_idx] = Serial7.read();
    Serial.println(runcam_buffer_received[runcam_idx], HEX);
    runcam_idx++;
    delay(1);
  }
  Serial.println("response");
}

// DOKU:
// https://www.runcam.com/download/runcam-digital-hd-system-protocol-v1-0.pdf
// https://support.runcam.com/hc/en-us/articles/360014537794-RunCam-Device-Protocol

// Possible Resonses:
// CC 1 1 E7 == Video Mode
// CC 1 2 E6 == Photo Mode