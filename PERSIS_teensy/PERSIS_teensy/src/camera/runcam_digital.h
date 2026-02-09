#ifndef RUNCAM_DIGITAL_H
#define RUNCAM_DIGITAL_H

class Runcam_digital
{

public:
    Runcam_digital(){};
    void setup();
    void switchCamState();
    void switchCam();
    void loop();
    void getResponseString();
};

#endif