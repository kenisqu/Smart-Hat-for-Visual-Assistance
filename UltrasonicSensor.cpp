/**
 * @file UltrasonicSensor.cpp
 * @brief HC-SR04 ultrasonic distance sensor implementation
 */

#include "UltrasonicSensor.h"

/**
 * @brief Constructor
 * @param trig Trigger pin
 * @param echo Echo pin
 */
UltrasonicSensor::UltrasonicSensor(uint8_t trig, uint8_t echo) 
  : trigPin(trig), echoPin(echo), lastDistance(0) {}

/**
 * @brief Initialize sensor pins
 */
void UltrasonicSensor::begin() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

/**
 * @brief Read distance with multi-sample averaging
 * @param samples Number of samples to average (default 3)
 * @return Distance in cm (0 if no valid reading)
 */
int UltrasonicSensor::readDistance(int samples) {
  long totalDuration = 0;
  int validReadings = 0;

  for (int i = 0; i < samples; i++) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    long duration = pulseIn(echoPin, HIGH, 30000);

    if (duration > 0) {
      totalDuration += duration;
      validReadings++;
    }
    delayMicroseconds(50);
  }

  if (validReadings == 0) return 0;

  int dist = (totalDuration / validReadings) * 0.034 / 2;
  lastDistance = (dist > 0 && dist <= 400) ? dist : 0;
  return lastDistance;
}

/**
 * @brief Get last reading without new measurement
 * @return Last distance reading
 */
int UltrasonicSensor::getLastDistance() const {
  return lastDistance;
}

