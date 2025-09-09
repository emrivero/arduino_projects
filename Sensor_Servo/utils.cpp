
const int vrX = A0;
const int DB = 10;

unsigned long lastLcd = 0;

int servoAngle;
int raw;
int servoPin = 13;

int lastShown = -999;

int deadband(int cur, int next)
{
    return (abs(cur - next) <= DB) ? cur : next;
}

int collapseJoystickValue(int value)
{
    return (value / 25) * 25;
}

int getVelocity(int value)
{
    static const int velocities[41] = {
        50, 50, 150, 150, 150,
        150, 150, 150, 150, 150,
        150, 150, 350, 350, 350,
        350, 350, 350, 350,

        0, 0, 0,

        350, 350, 350, 350,
        350, 350, 350, 150, 150,
        150, 150, 150, 150, 150,
        150, 150, 150, 50, 50};

    int idx = (int)round(value / 25.0);
    idx = constrain(idx, 0, 40);
    return velocities[idx];
}

int getAcceleration(int value)
{
    static const int accs[9] = {-3, -3, -2, -1, 0, 1, 2, 3, 3};
    int idx = (int)round(value / 125.0);
    idx = constrain(idx, 0, 8);
    return accs[idx];
}

void maybeUpdateLcd(int angle, int vel, int acc)
{
    unsigned long now = millis();
    if (angle != lastShown && now - lastLcd >= 100)
    { // 100 ms = 10 Hz
        char buf[17];
        snprintf(buf, sizeof(buf), "Grados: %3d", angle);
        lcdPrintAt(0, 0, buf);
        snprintf(buf, sizeof(buf), "Vel: %3d", vel);
        lcdPrintAt(1, 0, buf);
        writeAngularV(vel, acc);
        lastShown = angle;
        lastLcd = now;
    }
}
