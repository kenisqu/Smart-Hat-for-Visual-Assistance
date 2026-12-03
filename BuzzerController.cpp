/**
 * @file BuzzerController.cpp
 * @brief Passive buzzer controller implementation
 */

#include "BuzzerController.h"

/**
 * @brief Constructor
 * @param p PWM-capable pin
 */
BuzzerController::BuzzerController(uint8_t p)
  : pin(p), currentFreq(0), currentPattern(OFF), lastToggleTime(0),
    toggleState(false), patternStartTime(0), status("OFF") {}

/**
 * @brief Initialize buzzer pin
 */
void BuzzerController::begin() {
  pinMode(pin, OUTPUT);
}

/**
 * @brief Set buzzer pattern
 * @param pattern Pattern type
 * @param frequency Tone frequency in Hz
 */
void BuzzerController::setPattern(Pattern pattern, int frequency) {
  if (currentPattern != pattern) {
    currentPattern = pattern;
    currentFreq = frequency;
    patternStartTime = millis();
    lastToggleTime = millis();
    toggleState = false;
  }
}

/**
 * @brief Update buzzer (call in main loop)
 */
void BuzzerController::update() {
  unsigned long currentTime = millis();

  switch (currentPattern) {
    case OFF:
      noTone(pin);
      status = "OFF";
      break;

    case CONTINUOUS:
      tone(pin, currentFreq);
      status = "CONTINUOUS";
      break;

    case FAST_BEEP:
      if (currentTime - lastToggleTime >= 150) {
        toggleState = !toggleState;
        toggleState ? tone(pin, currentFreq) : noTone(pin);
        lastToggleTime = currentTime;
      }
      status = "FAST_BEEP";
      break;

    case SLOW_BEEP:
      if (currentTime - lastToggleTime >= 350) {
        toggleState = !toggleState;
        toggleState ? tone(pin, currentFreq) : noTone(pin);
        lastToggleTime = currentTime;
      }
      status = "SLOW_BEEP";
      break;

    case TEMP_ALERT:
      if (currentTime - patternStartTime < 400) {
        tone(pin, currentFreq);
      } else {
        noTone(pin);
      }
      status = "TEMP_ALERT";
      break;

    case HUMIDITY_ALERT:
      {
        unsigned long elapsed = currentTime - patternStartTime;
        if (elapsed < 600) {
          if ((elapsed % 200) < 100) {
            tone(pin, currentFreq);
          } else {
            noTone(pin);
          }
        } else {
          noTone(pin);
        }
        status = "HUMIDITY_ALERT";
      }
      break;
  }
}

/**
 * @brief Get current status string
 * @return Status description
 */
String BuzzerController::getStatus() const {
  return status;
}

/**
 * @brief Test buzzer with simple tone
 * @param frequency Test frequency
 * @param duration Test duration in ms
 */
void BuzzerController::test(int frequency, int duration) {
  tone(pin, frequency, duration);
}

/**
 * @brief Get pattern start time (for alert patterns)
 * @return Pattern start time in ms
 */
unsigned long BuzzerController::getPatternStartTime() const {
  return patternStartTime;
}

