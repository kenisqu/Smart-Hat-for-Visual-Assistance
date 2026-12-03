/**
 * @file VibrationMotor.cpp
 * @brief PWM-controlled vibration motor implementation
 */

#include "VibrationMotor.h"

/**
 * @brief Constructor
 * @param p PWM-capable pin
 * @param dur Vibration duration in ms (default 3000)
 * @param inten PWM intensity 0-255 (default 200)
 */
VibrationMotor::VibrationMotor(uint8_t p, unsigned long dur, int inten)
  : pin(p), active(false), startTime(0), duration(dur), intensity(inten), status("OFF") {}

/**
 * @brief Initialize motor pin
 */
void VibrationMotor::begin() {
  pinMode(pin, OUTPUT);
  analogWrite(pin, 0);
}

/**
 * @brief Start vibration
 */
void VibrationMotor::start() {
  if (!active) {
    active = true;
    startTime = millis();
    status = "ACTIVE";
  }
}

/**
 * @brief Stop vibration immediately
 */
void VibrationMotor::stop() {
  active = false;
  analogWrite(pin, 0);
  status = "OFF";
}

/**
 * @brief Update motor state (call in main loop)
 */
void VibrationMotor::update() {
  if (active) {
    unsigned long currentTime = millis();
    if (currentTime - startTime < duration) {
      analogWrite(pin, intensity);
    } else {
      stop();
    }
  }
}

/**
 * @brief Check if motor is active
 * @return True if vibrating
 */
bool VibrationMotor::isActive() const {
  return active;
}

/**
 * @brief Get status string
 * @return Status description
 */
String VibrationMotor::getStatus() const {
  return status;
}

/**
 * @brief Set intensity
 * @param inten PWM value 0-255
 */
void VibrationMotor::setIntensity(int inten) {
  intensity = constrain(inten, 0, 255);
}

/**
 * @brief Set duration
 * @param dur Duration in ms
 */
void VibrationMotor::setDuration(unsigned long dur) {
  duration = dur;
}

/**
 * @brief Test motor with short pulse
 * @param testDuration Test duration in ms (default 200)
 */
void VibrationMotor::test(int testDuration) {
  analogWrite(pin, intensity);
  delay(testDuration);
  analogWrite(pin, 0);
}

