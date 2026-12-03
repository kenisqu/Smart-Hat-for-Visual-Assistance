// /**
//  * @file TempHumiditySensor.h
//  * @brief DHT11 temperature and humidity sensor wrapper class
//  */

// #ifndef TEMP_HUMIDITY_SENSOR_H
// #define TEMP_HUMIDITY_SENSOR_H

// #include <Arduino.h>
// #include <DHT11.h>

// /**
//  * @class TempHumiditySensor
//  * @brief DHT11 temperature and humidity sensor with rate limiting
//  */
// class TempHumiditySensor {
// private:
//   DHT11 sensor;
//   int temperature;
//   int humidity;
//   unsigned long lastReadTime;
//   unsigned long readInterval;

// public:
//   TempHumiditySensor(uint8_t pin, unsigned long interval = 1000);
//   void begin();
//   bool read();
//   int getTemperature() const;
//   int getHumidity() const;
// };

// #endif

