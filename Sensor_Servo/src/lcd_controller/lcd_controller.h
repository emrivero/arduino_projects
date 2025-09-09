#include <LiquidCrystal.h>
#include "timer/timer.h"

struct LcdController
{
    Timer &timer;
    LiquidCrystal &lcd;
    LcdController(LiquidCrystal &lcd, Timer &t);
    void print(const char *text, unsigned long now, bool cond = true);
    void writeAngularV(int ms, int acc);
};
