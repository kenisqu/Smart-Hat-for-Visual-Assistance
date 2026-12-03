/**
 * @file LightSensor.cpp
 * @brief TEMT6000 ambient light sensor implementation
 */

#include "LightSensor.h"

/**
 * @brief Constructor
 * @param p Analog pin
 */
LightSensor::LightSensor(uint8_t p) 
  : pin(p), lightLevel(0) {}

/**
 * @brief Initialize sensor pin
 */
void LightSensor::begin() {
  pinMode(pin, INPUT);
}

/**
 * @brief Read light level
 * @return Analog reading (0-1023)
 */
int LightSensor::readLight() {
  lightLevel = analogRead(pin);
  return lightLevel;
}

/**
 * @brief Get last light reading
 * @return Last light level
 */
int LightSensor::getLightLevel() const {
  return lightLevel;
}

/**
 * @brief Check if environment is dark
 * @param threshold Dark threshold (default 50)
 * @return True if dark
 */
bool LightSensor::isDark(int threshold) const {
  return lightLevel < threshold;
}

