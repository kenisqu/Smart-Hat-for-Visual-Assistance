/**
 * @file LightSensor.h
 * @brief TEMT6000 ambient light sensor class
 */

#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include <Arduino.h>

/**
 * @class LightSensor
 * @brief TEMT6000 ambient light sensor
 */
class LightSensor {
private:
  uint8_t pin;
  int lightLevel;

public:
  LightSensor(uint8_t p);
  void begin();
  int readLight();
  int getLightLevel() const;
  bool isDark(int threshold = 50) const;
};

#endif

