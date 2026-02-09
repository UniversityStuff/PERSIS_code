#ifndef MOTOR_SERIAL2_H
#define MOTOR_SERIAL2_H

class MotorSerial2
{
public:
    MotorSerial2(){};

    long RPM2VACTUAL(float RPM, float fullstep_angle, int step_resolution);
    long mmmin2VACTUAL(float mmmin, float fullstep_angle, int step_resolution);
    void motor_setup();
    void motor_loop(float speed1, float speed2, float speed3, float speed4, float speed5);
};

#endif
