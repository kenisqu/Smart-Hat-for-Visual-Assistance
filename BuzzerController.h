/**
 * @file BuzzerController.h
 * @brief Passive buzzer controller with non-blocking patterns
 */

#ifndef BUZZER_CONTROLLER_H
#define BUZZER_CONTROLLER_H

#include <Arduino.h>

/**
 * @class BuzzerController
 * @brief Passive buzzer with non-blocking pattern generation
 */
class BuzzerController {
public:
  enum Pattern {
    OFF = 0,
    CONTINUOUS = 1,
    FAST_BEEP = 2,
    SLOW_BEEP = 3,
    TEMP_ALERT = 4,
    HUMIDITY_ALERT = 5
  };

private:
  uint8_t pin;
  int currentFreq;
  Pattern currentPattern;
  unsigned long lastToggleTime;
  bool toggleState;
  unsigned long patternStartTime;
  String status;

public:
  BuzzerController(uint8_t p);
  void begin();
  void setPattern(Pattern pattern, int frequency = 1000);
  void update();
  String getStatus() const;
  void test(int frequency = 1000, int duration = 200);
  unsigned long getPatternStartTime() const;
};

#endif

