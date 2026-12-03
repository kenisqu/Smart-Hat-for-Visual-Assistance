/**
 * @file UltrasonicSensor.h
 * @brief HC-SR04 ultrasonic distance sensor class
 */

#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <Arduino.h>

/**
 * @class UltrasonicSensor
 * @brief HC-SR04 ultrasonic distance sensor with multi-sample averaging
 */
class UltrasonicSensor {
private:
  uint8_t trigPin;
  uint8_t echoPin;
  int lastDistance;

public:
  UltrasonicSensor(uint8_t trig, uint8_t echo);
  void begin();
  int readDistance(int samples = 3);
  int getLastDistance() const;
};

#endif

