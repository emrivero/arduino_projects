#pragma once
#include <Arduino.h>
#include "timer/timer.h"

enum SensorState : uint8_t
{
    IDLE,
    PRE_TRIGGER_LOW,
    TRIGGER_HIGH,
    WAIT_ECHO_START,
    WAIT_ECHO_END
};

struct Sensor
{
    // Pines
    int triggerPin;
    int echoPin;

    // Estado
    SensorState state = IDLE;

    // Tiempos (µs)
    unsigned long tEchoStart = 0;    // cuando ECHO sube
    unsigned long tStateEntered = 0; // marca de entrada a estado (para timeouts)

    // Medición
    unsigned long echoTimeUs = 0;
    float distanceCm = -1.0f; // -1 => sin eco / timeout

    // Timers (en µs)
    Timer scanTimerUs;   // separación entre disparos (≥65 ms)
    Timer preLowTimerUs; // asegurar 2 µs en LOW antes del pulso
    Timer pulseTimerUs;  // mantener 10 µs en HIGH

    // Constantes
    static constexpr unsigned long SCAN_INTERVAL_US = 65000UL;     // 65 ms
    static constexpr unsigned long PRE_LOW_US = 5UL;               // 2 µs
    static constexpr unsigned long TRIGGER_PULSE_US = 10UL;        // 10 µs
    static constexpr unsigned long ECHO_START_TIMEOUT_US = 8000UL; // 3 ms
    static constexpr unsigned long ECHO_HIGH_TIMEOUT_US = 30000UL; // 25 ms
    static constexpr float CM_PER_US = 0.0343f;                    // velocidad sonido

    // CTOR
    Sensor(int trigPin, int ePin)
        : triggerPin(trigPin),
          echoPin(ePin),
          scanTimerUs(SCAN_INTERVAL_US),
          preLowTimerUs(PRE_LOW_US),
          pulseTimerUs(TRIGGER_PULSE_US) {}

    void init();
    void scan(); // llamar en cada loop()
    float distance() const { return distanceCm; }
};
