/**
 * @file VibrationMotor.h
 * @brief PWM-controlled vibration motor class
 */

#ifndef VIBRATION_MOTOR_H
#define VIBRATION_MOTOR_H

#include <Arduino.h>

/**
 * @class VibrationMotor
 * @brief PWM-controlled vibration motor with timing control
 */
class VibrationMotor {
private:
  uint8_t pin;
  bool active;
  unsigned long startTime;
  unsigned long duration;
  int intensity;
  String status;

public:
  VibrationMotor(uint8_t p, unsigned long dur = 3000, int inten = 200);
  void begin();
  void start();
  void stop();
  void update();
  bool isActive() const;
  String getStatus() const;
  void setIntensity(int inten);
  void setDuration(unsigned long dur);
  void test(int testDuration = 200);
};

#endif

