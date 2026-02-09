#ifndef COMM_RSXM_UART_H
#define COMM_RSXM_UART_H

#include <Arduino.h> // Include the appropriate header file


struct returnData
{
  int16_t id;
  int16_t data;
  int16_t message_id;
};

class Comm_RSXM_UART
{

public:
    Comm_RSXM_UART() {};
    void setup();
    returnData handleIncomingMessage(int status);
    void loop();
    void sendData(int status, int id1, int16_t data1, int id2, int16_t data2, int id3, int16_t data3, int id4, int16_t data4, uint32_t millis);
};

#endif