#include <Arduino.h>
#include <FastCRC.h>
#include <comm/comm_RSXM_UART.h>
#include "comm_RSXM_UART.h"

FastCRC16 CRC16;
unsigned long mytime = 0;
byte msg_id = 0;
int myCRC;
byte corrupedDataCounter = 0;

void Comm_RSXM_UART::setup()
{
  Serial1.begin(38400, SERIAL_8N1);
}

returnData Comm_RSXM_UART::handleIncomingMessage(int status)
{

  returnData returnData;
  returnData.id = 0;

  byte incomingMessage[24];
  if (Serial1.available() >= 24)
  {
    Serial.println("Message available");
    Serial1.readBytes(incomingMessage, 24);

    byte messageId = incomingMessage[0];
    unsigned long timestamp = (unsigned long)incomingMessage[18] << 16 |
                              (unsigned long)incomingMessage[19] << 8 |
                              (unsigned long)incomingMessage[20];
    unsigned int checksum = (unsigned int)incomingMessage[22] << 8 |
                            (unsigned int)incomingMessage[23];

    incomingMessage[22] = 0x00;
    incomingMessage[23] = 0x00;

    myCRC = CRC16.mcrf4xx(incomingMessage, 24);

    Serial.print("Received CRC: ");
    Serial.println(checksum);
    Serial.print("Calculated CRC: ");
    Serial.println(myCRC);

    // Check if the message got corrupted
    if (myCRC != checksum)
    {
      Serial.println("CRC Error");
      corrupedDataCounter++;

      // If to many corrupted messages are received, flush the buffer
      if (corrupedDataCounter > 3)
      {
        Serial.println("To many CRC Errors");
        corrupedDataCounter = 0;
        Serial1.flush();
        Serial1.end();
        Serial1.begin(38400, SERIAL_8N1);
      }

      return returnData;
    }

    // Send an acknowledge message
    sendData(status, 101, messageId, 0, 0, 0, 0, 0, 0, 0);

    returnData.id = incomingMessage[2];
    returnData.data = (incomingMessage[3] << 8) | incomingMessage[4];
    returnData.message_id = messageId;
  }

  return returnData;
}

void Comm_RSXM_UART::sendData(int status, int id1, int16_t data1, int id2, int16_t data2, int id3, int16_t data3, int id4, int16_t data4, uint32_t mytime)
{
  byte message[24];

  message[0] = msg_id;
  message[1] = status;
  message[2] = id1;
  message[3] = highByte(data1);
  message[4] = lowByte(data1);
  message[5] = id2;
  message[6] = highByte(data2);
  message[7] = lowByte(data2);
  message[8] = id3;
  message[9] = highByte(data3);
  message[10] = lowByte(data3);
  message[11] = id4;
  message[12] = highByte(data4);
  message[13] = lowByte(data4);
  message[14] = 0x00;
  message[15] = 0x00;
  message[16] = 0x00;
  message[17] = 0x00;
  message[18] = 0x00;
  message[19] = (byte)(mytime >> 16);
  message[20] = (byte)(mytime >> 8);
  message[21] = (byte)mytime;
  message[22] = 0x00;
  message[23] = 0x00;

  myCRC = CRC16.mcrf4xx(message, 24);
  message[22] = (byte)(myCRC >> 8);
  message[23] = (byte)myCRC;

  Serial1.write(message, 24);
  msg_id++;
}