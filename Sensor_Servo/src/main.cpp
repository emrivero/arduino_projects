#include <Arduino.h>
#include <Servo.h>
#include <LiquidCrystal.h>
#include "timer/timer.h"
#include "servo_controller/servo_controller.h"
#include "lcd_controller/lcd_controller.h"
#include "sensor/sensor.h"

int servoPin = A2;

Servo servoMotor;
LiquidCrystal lcd(7, 6, 5, 4, 3, 2);
Timer servoTimer(60);
Timer lcdTimer(160);

ServoController servoController(servoMotor, servoTimer);
LcdController lcdController(lcd, lcdTimer);
int Trigger = A0;
int Echo = A1;
Sensor sensor = Sensor(Trigger, Echo);

void setup()
{
  lcd.begin(16, 2); // ← obligatorio
  sensor.init();
  servoMotor.attach(servoPin);
  servoController.goTo(5);
  lcdController.print("Iniciando...", 0, true);
}

void loop()
{
  unsigned long now = millis();
  char text[32];

  servoController.move(2, now);
  sensor.scan();
  char angleBuf[32];
  float distance = sensor.distance();

  // strcpy(text, "Dist: "); // copia inicial
  // if (distance == -1)
  // {
  //   strcat(text, "Sin datos");
  // }
  // else
  // {
  //   dtostrf(sensor.distance(), 6, 0, angleBuf);
  //   strcat(text, angleBuf);
  //   strcat(text, "cm");
  // }
  // lcdController.print(text, now);
}