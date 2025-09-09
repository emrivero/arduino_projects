#include "servo_controller/servo_controller.h"

ServoController::ServoController(Servo &s, Timer &t) : servo(s), timer(t)
{
    vel = 0;
}

void ServoController::move(unsigned long stepDeg, unsigned long now)
{
    if (timer.ready(now) && stepDeg != 0)
    {
        vel = stepDeg;
        angle = constrain(angle + (stepDeg * direction), 5, 170);

        servo.write(angle);
        if (angle >= 170)
        {
            direction = -1;
        }

        if (angle <= 5)
        {
            direction = 1;
        }
    }
};