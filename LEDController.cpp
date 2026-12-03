/**
 * @file LEDController.cpp
 * @brief Dual LED controller implementation
 */

#include "LEDController.h"

/**
 * @brief Constructor
 * @param red Red LED pin
 * @param green Green LED pin
 */
LEDController::LEDController(uint8_t red, uint8_t green)
  : redPin(red), greenPin(green), status("OFF") {}

/**
 * @brief Initialize LED pins
 */
void LEDController::begin() {
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
}

/**
 * @brief Set LED mode
 * @param mode Display mode
 */
void LEDController::setMode(Mode mode) {
  switch (mode) {
    case GREEN:
      digitalWrite(redPin, LOW);
      digitalWrite(greenPin, HIGH);
      status = "GREEN";
      break;

    case RED:
      digitalWrite(redPin, HIGH);
      digitalWrite(greenPin, LOW);
      status = "RED";
      break;

    case FLASH_BOTH:
      {
        bool flashState = (millis() % 400) < 200;
        digitalWrite(redPin, flashState ? HIGH : LOW);
        digitalWrite(greenPin, flashState ? HIGH : LOW);
        status = "FLASH_BOTH";
      }
      break;

    case OFF:
      digitalWrite(redPin, LOW);
      digitalWrite(greenPin, LOW);
      status = "OFF";
      break;
  }
}

/**
 * @brief Get current status
 * @return Status string
 */
String LEDController::getStatus() const {
  return status;
}

/**
 * @brief Test LEDs with sequence
 */
void LEDController::test() {
  digitalWrite(redPin, HIGH);
  delay(300);
  digitalWrite(redPin, LOW);
  digitalWrite(greenPin, HIGH);
  delay(300);
}

