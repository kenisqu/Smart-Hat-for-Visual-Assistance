// /**
//  * @file TempHumiditySensor.cpp
//  * @brief DHT11 temperature and humidity sensor implementation
//  */

// #include "TempHumiditySensor.h"

// /**
//  * @brief Constructor
//  * @param pin Digital pin
//  * @param interval Minimum read interval in ms (default 1000)
//  */
// TempHumiditySensor::TempHumiditySensor(uint8_t pin, unsigned long interval)
//   : sensor(pin), temperature(0), humidity(0), lastReadTime(0), readInterval(interval) {}

// /**
//  * @brief Initialize sensor (no special setup needed for DHT11)
//  */
// void TempHumiditySensor::begin() {}

// /**
//  * @brief Read temperature and humidity with rate limiting
//  * @return True if new reading was taken
//  */
// bool TempHumiditySensor::read() {
//   unsigned long currentTime = millis();
//   if (currentTime - lastReadTime >= readInterval) {
//     int result = sensor.readTemperatureHumidity(temperature, humidity);
//     lastReadTime = currentTime;

//     if (result != 0) {
//       Serial.print("DHT11 Error: ");
//       Serial.println(DHT11::getErrorString(result));
//       return false;
//     }
//     return true;
//   }
//   return false;
// }

// /**
//  * @brief Get temperature
//  * @return Temperature in °C
//  */
// int TempHumiditySensor::getTemperature() const {
//   return temperature;
// }

// /**
//  * @brief Get humidity
//  * @return Humidity in %
//  */
// int TempHumiditySensor::getHumidity() const {
//   return humidity;
// }

