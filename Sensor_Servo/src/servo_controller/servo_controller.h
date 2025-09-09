#pragma once
#include <Arduino.h>
#include <Servo.h>
#include "timer/timer.h"

struct ServoController
{
    unsigned int angle = 0;
    int direction = 1;
    Servo &servo;
    Timer &timer;
    unsigned long vel;
    ServoController(Servo &s, Timer &t);
    void goTo(unsigned int ang)
    {
        servo.write(ang);
        angle = ang;
    }
    void move(unsigned long velocity, unsigned long now);
};