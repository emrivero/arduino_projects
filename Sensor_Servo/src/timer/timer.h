#pragma once

struct Timer
{
    unsigned long last = 0;
    unsigned long interval;
    Timer(unsigned long interval);
    bool ready(unsigned long now);
    void reset(unsigned long now);
};
