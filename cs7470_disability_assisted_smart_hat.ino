/* 
  Assistive Hat System for Visually Impaired Users
  
  Scenarios:
  1. Ultrasonic → Buzzer: Wall proximity alert
  2. PIR → Vibration: Human presence (3s pulse)
  3. Light → LED: Night walking visibility (1Hz blink)
*/

#include "UltrasonicSensor.h"
#include "PIRSensor.h"
#include "LightSensor.h"
#include "BuzzerController.h"
#include "VibrationMotor.h"
#include "LEDController.h"

// Pin Definitions
#define TRIG_PIN 12
#define ECHO_PIN 13
#define PIR_PIN 5
#define LIGHTSENSOR_PIN A0
#define BUZZER_PIN 11
#define VIBRATION_PIN 9
#define LED_RED 8
#define LED_GREEN 10

// Thresholds
#define DISTANCE_CLOSE 20   // 20 cm distance
#define DISTANCE_MEDIUM 50
#define DISTANCE_FAR 100
#define LIGHT_DARK 100

// Timing
#define LOOP_RATE_MS 200       // 5 Hz main loop

// Sensor & Actuator Objects
UltrasonicSensor ultrasonic(TRIG_PIN, ECHO_PIN);
PIRSensor pir(PIR_PIN);
LightSensor lightSensor(LIGHTSENSOR_PIN);
BuzzerController buzzer(BUZZER_PIN);
VibrationMotor vibration(VIBRATION_PIN, 3000, 200);
LEDController leds(LED_RED, LED_GREEN);

// Sensor Data Structure
struct SensorData {
  int distance;
  bool motion;
  int lightLevel;
  int temperature;
  int humidity;
};

// Scenario Enum
enum Scenario {
  SCENARIO_DISTANCE_TO_BUZZER = 1,
  SCENARIO_PIR_TO_VIBRATION = 2,
  SCENARIO_LIGHT_TO_LED = 3,
};

//Define Data
int new_distance;
int old_distance;

void executeApplicationLogic(const SensorData& sensors);

void setup() {
  Serial.begin(9600);
  Serial.println("\n========================================");
  Serial.println("  Assistive Hat System");
  Serial.println("========================================\n");

  ultrasonic.begin();
  Serial.println("  Ultrasonic sensor initialized");
  pir.begin();
  Serial.println("  PIR sensor initialized");
  lightSensor.begin();
  Serial.println("  Light sensor initialized");
  buzzer.begin();
  Serial.println("  Buzzer initialized");
  vibration.begin();
  Serial.println("  Vibration motor initialized");
  leds.begin();
  Serial.println("  LEDs initialized");

  // Test actuators
  buzzer.test(1000, 200);
  delay(300);
  vibration.test(200);
  digitalWrite(LED_RED, HIGH);
  delay(200);
  digitalWrite(LED_RED, LOW);
  Serial.println(" Actuators tested");

  // PIR warm-up
  Serial.println("PIR warming up...");
  for (int i = 5; i > 0; i--) {
    Serial.print(i);
    Serial.print("...");
    delay(1000);
  }
  Serial.println("Ready!\n");

  // init distance 
  new_distance = 0;
  old_distance = 0; 
}

// ============================================================================
// MAIN LOOP
// ============================================================================
void loop() {
  unsigned long startTime = millis();

  // Read sensors
  SensorData sensors;
  sensors.distance = ultrasonic.readDistance(3);
  sensors.motion = pir.readMotion();
  sensors.lightLevel = lightSensor.readLight();
  sensors.temperature = 0;
  sensors.humidity = 0;

  // Execute application logic
  executeApplicationLogic(sensors);

  // Print status (1Hz)
  static unsigned long lastPrint = 0;
  if (millis() - lastPrint >= 1000) {
    lastPrint = millis();
    Serial.print("[");
    Serial.print(millis() / 1000);
    Serial.print("s] D:");
    Serial.print(sensors.distance > 0 ? String(sensors.distance) + "cm" : "---");
    Serial.print(" | PIR:");
    Serial.print(sensors.motion ? "Y" : "N");
    Serial.print(" | Light:");
    Serial.print(sensors.lightLevel);
    Serial.print(" | Buz:");
    Serial.print(buzzer.getStatus());
    Serial.print(" | Vib:");
    Serial.println(vibration.getStatus());
  }

  // Loop timing
  unsigned long elapsed = millis() - startTime;
  if (elapsed < LOOP_RATE_MS) {
    delay(LOOP_RATE_MS - elapsed);
  }
}

// ============================================================================
// APPLICATION LOGIC - Modify scenarios here
// ============================================================================
void executeApplicationLogic(const SensorData& sensors) {
  
  for (int scenario = SCENARIO_DISTANCE_TO_BUZZER; scenario <= SCENARIO_LIGHT_TO_LED; scenario++) {
    
    switch (scenario) {
      
      // ===================================================================
      // SCENARIO 1: Wall Proximity Alert (Ultrasonic → Buzzer)
      // ===================================================================
      // LOGIC: Closer to wall = more urgent beeping
      //        Far from wall = slower beeping to silent
      // ===================================================================
      case SCENARIO_DISTANCE_TO_BUZZER:
        {
          old_distance = new_distance;
          int dist = sensors.distance;
          new_distance = dist;
          if (old_distance >= new_distance) {
            if (dist > 0 && dist <= DISTANCE_CLOSE) {
              buzzer.setPattern(BuzzerController::CONTINUOUS, 2000);
            } else if (dist > DISTANCE_CLOSE && dist <= DISTANCE_MEDIUM) {
              buzzer.setPattern(BuzzerController::FAST_BEEP, 1500);
            } else if (dist > DISTANCE_MEDIUM && dist <= DISTANCE_FAR) {
              buzzer.setPattern(BuzzerController::SLOW_BEEP, 1000);
            } else {
              buzzer.setPattern(BuzzerController::OFF);
            }
          }
          else {
            buzzer.setPattern(BuzzerController::OFF);
          }
          buzzer.update();
        }
        break;

      // ===================================================================
      // SCENARIO 2: Human Presence Alert (PIR → Vibration)
      // ===================================================================
      // LOGIC: Motion detected = vibrate for 3 seconds (one-shot)
      //        Motion cleared = reset for next detection
      // ===================================================================
      case SCENARIO_PIR_TO_VIBRATION:
        {
          if (pir.isRisingEdge()) {
            vibration.start();
          }
          if (pir.isFallingEdge()) {
            vibration.stop();
          }
          vibration.update();
        }
        break;

      // ===================================================================
      // SCENARIO 3: Night Walking Visibility (Light → Red LED)
      // ===================================================================
      // LOGIC: Dark environment = red LED blinks at 1 Hz for visibility
      //        Bright environment = green LED steady (normal mode)
      // ===================================================================
      case SCENARIO_LIGHT_TO_LED:
        {
          if (sensors.lightLevel < LIGHT_DARK) {
            bool ledState = (millis() % 1000) < 500;
            digitalWrite(LED_RED, ledState ? HIGH : LOW);
            digitalWrite(LED_GREEN, LOW);
          } else {
            digitalWrite(LED_RED, LOW);
            digitalWrite(LED_GREEN, HIGH);
          }
        }
        break;

      // ===================================================================
      // ADD MORE SCENARIOS HERE
      // ===================================================================
      // Example:
      // case SCENARIO_YOUR_NEW_FEATURE:
      //   if (sensors.temperature > TEMP_HIGH) {
      //     buzzer.setPattern(BuzzerController::TEMP_ALERT, 400);
      //   }
      //   buzzer.update();  // Don't forget to update!
      //   break;
      // ===================================================================
      
      default:
        // Unknown scenario
        break;
    }
  }
}
