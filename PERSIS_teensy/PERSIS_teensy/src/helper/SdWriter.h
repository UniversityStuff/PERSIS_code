#ifndef SW_WRITER_H
#define SW_WRITER_H

#include <Arduino.h>

class SdWriter
{
public:
    SdWriter() {};

    void setup();
    void setFlightMode();
    void setTestMode();
    byte getFlightMode();
    void deactivateTof();
    byte getTofStatus();
    void enableTof();
    void writeResetReason(String reason);
    void loop();
    String getResetReason();
    void writeData(String key, byte value);
    void deleteData();
    void closeFile();
    void writeData(String key, String value);
};

#endif