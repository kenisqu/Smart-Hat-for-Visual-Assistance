/**
 * @file PIRSensor.h
 * @brief HC-SR501 PIR motion sensor class
 */

#ifndef PIR_SENSOR_H
#define PIR_SENSOR_H

#include <Arduino.h>

/**
 * @class PIRSensor
 * @brief HC-SR501 PIR motion sensor with edge detection
 */
class PIRSensor {
private:
  uint8_t pin;
  bool lastState;
  bool currentState;

public:
  PIRSensor(uint8_t p);
  void begin();
  bool readMotion();
  bool isRisingEdge() const;
  bool isFallingEdge() const;
  bool getState() const;
};

#endif

