#pragma once
#include <Arduino.h>

constexpr uint8_t IN1 = 11;  // пины левого мотора, ШИМ
constexpr uint8_t IN2 = 6;
constexpr uint8_t IN3 = 5;  // пины правого мотора, ШИМ
constexpr uint8_t IN4 = 3;

constexpr uint8_t LEFT_SENS = A0;   // пин левого датчика линии
constexpr uint8_t RIGHT_SENS = A1;  // пин правого датчика линии

constexpr uint8_t TRIG = 12;  // цифровые пины HC-SR04
constexpr uint8_t ECHO = 13;

void robotInit();
void motors(int16_t speed1, int16_t speed2);
void wheelsTest();
void startTest();
void driveTest(int16_t pwm, uint32_t time);
void lineSensors();
void distance();
