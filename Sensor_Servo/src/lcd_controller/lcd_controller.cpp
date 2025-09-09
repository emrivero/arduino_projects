#include <Arduino.h>
#include "lcd_controller/lcd_controller.h"
#include "timer/timer.h"

struct LcdText
{
    char first[17];
    char second[17];

    void load(const char *text)
    {
        // inicializa con espacios y nulos
        memset(first, ' ', 16);
        first[16] = '\0';
        memset(second, ' ', 16);
        second[16] = '\0';

        const char *p = text;
        uint8_t i = 0;

        // primera línea hasta '\n' o fin o 16 chars
        while (*p && *p != '\n' && i < 16)
        {
            first[i++] = *p++;
        }

        // si había salto de línea, avanza
        if (*p == '\n')
            ++p;

        // segunda línea hasta fin o 16 chars
        i = 0;
        while (*p && i < 16)
        {
            second[i++] = *p++;
        }
    }
};

constexpr byte piChar[] = {
    B00000,
    B00000,
    B11111,
    B01001,
    B01001,
    B01001,
    B01001,
    B00000};

LcdController::LcdController(LiquidCrystal &l, Timer &t) : timer(t), lcd(l) {}

void LcdController::print(const char *text, unsigned long now, bool cond)
{
    if (!(cond && (now == 0 || timer.ready(now))))
        return;

    LcdText lines;
    lines.load(text);

    lcd.setCursor(0, 0);
    lcd.print(lines.first);
    lcd.setCursor(0, 1);
    lcd.print(lines.second);
}

// void LcdController::writeAngularV(int ms, int acc)
// {

//     int hz = round((1.0 / ms)) * 1000;
//     char buf[10];
//     snprintf(buf, sizeof(buf), "%d", hz * acc);
//     lcd.setCursor(6, 1);
//     lcd.print(buf);
//     lcd.setCursor(7, 1);
//     lcd.write(byte(0));
//     snprintf(buf, sizeof(buf), "/%d", 180);
//     lcd.setCursor(8, 1);
//     lcd.print(buf);
// }