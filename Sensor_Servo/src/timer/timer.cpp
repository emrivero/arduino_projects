#include "timer/timer.h"
#include <Arduino.h>

Timer::Timer(unsigned long i) : last(0), interval(i) {}

bool Timer::ready(unsigned long now)
{
    if (now - last >= interval)
    {
        last += interval;
        return true;
    }
    return false;
}

void Timer::reset(unsigned long now)
{
    last = now;
}