/**
 * @file LEDController.h
 * @brief Dual LED controller class
 */

#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include <Arduino.h>

/**
 * @class LEDController
 * @brief Dual LED controller with priority-based display
 */
class LEDController {
public:
  enum Mode {
    GREEN,
    RED,
    FLASH_BOTH,
    OFF
  };

private:
  uint8_t redPin;
  uint8_t greenPin;
  String status;

public:
  LEDController(uint8_t red, uint8_t green);
  void begin();
  void setMode(Mode mode);
  String getStatus() const;
  void test();
};

#endif

