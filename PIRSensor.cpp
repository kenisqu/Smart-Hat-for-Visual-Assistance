/**
 * @file PIRSensor.cpp
 * @brief HC-SR501 PIR motion sensor implementation
 */

#include "PIRSensor.h"

/**
 * @brief Constructor
 * @param p Digital pin
 */
PIRSensor::PIRSensor(uint8_t p) 
  : pin(p), lastState(false), currentState(false) {}

/**
 * @brief Initialize sensor pin
 */
void PIRSensor::begin() {
  pinMode(pin, INPUT);
}

/**
 * @brief Read motion detection state
 * @return True if motion detected
 */
bool PIRSensor::readMotion() {
  lastState = currentState;
  currentState = (digitalRead(pin) == HIGH);
  return currentState;
}

/**
 * @brief Check if motion just started (rising edge)
 * @return True if motion just detected
 */
bool PIRSensor::isRisingEdge() const {
  return currentState && !lastState;
}

/**
 * @brief Check if motion just stopped (falling edge)
 * @return True if motion just cleared
 */
bool PIRSensor::isFallingEdge() const {
  return !currentState && lastState;
}

/**
 * @brief Get current state
 * @return Current motion state
 */
bool PIRSensor::getState() const {
  return currentState;
}

