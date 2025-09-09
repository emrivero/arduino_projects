#include "sensor.h"

void Sensor::init()
{
    pinMode(triggerPin, OUTPUT);
    pinMode(echoPin, INPUT);
    digitalWrite(triggerPin, LOW);
    state = IDLE;
    distanceCm = -1.0f;
    echoTimeUs = 0;
    tEchoStart = 0;
    tStateEntered = 0;
}

void Sensor::scan()
{
    const unsigned long now = micros();

    switch (state)
    {
    case IDLE:
    {
        digitalWrite(triggerPin, LOW);
        if (scanTimerUs.ready(now))
        {
            state = PRE_TRIGGER_LOW;
            tStateEntered = now;
            preLowTimerUs.reset(now);
            scanTimerUs.reset(now); // espaciar desde INICIO
        }
    }
    break;

    case PRE_TRIGGER_LOW:
    {
        digitalWrite(triggerPin, LOW);
        if (preLowTimerUs.ready(now))
        {
            state = TRIGGER_HIGH;
            tStateEntered = now;
            pulseTimerUs.reset(now);
        }
    }
    break;

    case TRIGGER_HIGH:
    {
        digitalWrite(triggerPin, HIGH);
        if (pulseTimerUs.ready(now))
        {
            digitalWrite(triggerPin, LOW);
            state = WAIT_ECHO_START;
            tStateEntered = now; // referencia para timeout de inicio
            tEchoStart = 0;
        }
    }
    break;

    case WAIT_ECHO_START:
    {
        // 1) Timeout “largo” como en pulseIn
        if (now - tStateEntered > ECHO_START_TIMEOUT_US)
        {
            state = IDLE;
            distanceCm = -1.0f;
            echoTimeUs = 0;
            break;
        }
        // 2) Leer ECHO en vivo (no el cacheado del inicio de frame)
        if (digitalRead(echoPin) == HIGH)
        {
            tEchoStart = now;
            state = WAIT_ECHO_END;
            tStateEntered = now; // arranca timeout de pulso largo
        }
    }
    break;

    case WAIT_ECHO_END:
    {
        if (now - tStateEntered > ECHO_HIGH_TIMEOUT_US)
        {
            state = IDLE;
            distanceCm = -1.0f;
            echoTimeUs = 0;
            break;
        }
        if (digitalRead(echoPin) == LOW)
        { // lectura en vivo
            const unsigned long dur = now - tEchoStart;
            echoTimeUs = dur;
            distanceCm = (dur * 0.5f) * CM_PER_US;
            if (distanceCm > 400.0f)
                distanceCm = 400.0f;
            state = IDLE;
        }
    }
    break;
    }
}
