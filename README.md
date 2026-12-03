# CS7470 Team 30 Project: Assistive Hat System

## Overview

A wearable environmental awareness system designed for visually impaired users. The device combines multiple sensors to detect obstacles, human presence, and environmental conditions, providing real-time audio-visual feedback through a priority-based alert system.

**Features:**
- Wall proximity alerts (buzzer)
- Human presence detection (vibration)
- Night walking visibility (LED)
- Modular sensor/actuator classes
- State machine for easy scenario modification

---

## Hardware Implementation

### Components

| Component | Model | Purpose | Interface |
|-----------|-------|---------|-----------|
| **Microcontroller** | Arduino Uno R3 | System controller | - |
| **Ultrasonic Sensor** | HC-SR04 | Obstacle detection (0-100cm) | Digital (Trig/Echo) |
| **PIR Motion Sensor** | HC-SR501 | Human presence detection | Digital |
| **Temperature/Humidity** | DHT11 | Environmental monitoring | Digital (One-wire) |
| **Light Sensor** | TEMT6000 | Ambient light sensing | Analog |
| **Buzzer** | Passive Buzzer | Audio alerts | PWM |
| **Vibration Motor** | DC 5V PWM Motor | Haptic feedback for PIR | PWM |
| **Visual Indicators** | 2x LEDs (Red/Green) | Status display | Digital |

### Schematic Diagram

```mermaid
graph LR
    A[Arduino Uno R3] -->|Digital| B[HC-SR04<br/>Ultrasonic]
    A -->|Digital| C[HC-SR501<br/>PIR Motion]
    A -->|Digital| D[DHT11<br/>Temp/Humidity]
    A -->|Analog| E[TEMT6000<br/>Light Sensor]
    A -->|PWM| F[Passive Buzzer]
    A -->|PWM| J[Vibration Motor]
    A -->|Digital| G[Red LED + 220Ω]
    A -->|Digital| H[Green LED + 220Ω]
    I[5V Power<br/>Battery/USB] --> A
    
    style A fill:#4a90e2,stroke:#333,color:#fff
    style B fill:#f39c12,stroke:#333
    style C fill:#9b59b6,stroke:#333,color:#fff,stroke-dasharray: 5 5
    style D fill:#f39c12,stroke:#333
    style E fill:#f39c12,stroke:#333
    style F fill:#e74c3c,stroke:#333,color:#fff
    style J fill:#e74c3c,stroke:#333,color:#fff,stroke-dasharray: 3 3
    style G fill:#e74c3c,stroke:#333,color:#fff
    style H fill:#27ae60,stroke:#333,color:#fff
    style I fill:#95a5a6,stroke:#333
```

### Physical Wiring

```
Arduino Uno R3
┌─────────────┐
│    D13 ────────► HC-SR04 ECHO
│    D12 ────────► HC-SR04 TRIG
│    D11 ────────► Buzzer
│    D10 ────────► Green LED (+ 220Ω)
│    D9  ────────► Vibration Motor (SIG)
│    D8  ────────► Red LED (+ 220Ω)
│    D5  ────────► HC-SR501 PIR OUT
│    D2  ────────► DHT11 DATA
│    A0  ────────► TEMT6000 SIG
│    5V  ────────► All VCC
│    GND ────────► All GND
└─────────────┘
```
All components operate at **5V** (no level shifting required):
- **Power Rails**: 5V and GND distributed via breadboard
- **LEDs**: Connected through 220Ω current-limiting resistors
- **DHT11**: Some modules may require 10kΩ pull-up on DATA line
- **TEMT6000**: Analog light sensor
- **HC-SR04 Ultrasonic**: D12/D13 (Trig/Echo)
- **HC-SR501 PIR**: 
  - **Jumper**: Set to **L position** (single trigger mode) for non-repeating detection
  - **Time Delay**: Adjust potentiometer **counterclockwise** for faster response (~3 seconds)
  - **Sensitivity**: Adjust potentiometer for desired detection range (3-7 meters)
  <!-- - **Warm-up**: Requires 30-60 seconds calibration time after power-on -->
- **Buzzer**: Passive type for tone generation via PWM
- **Vibration Motor**: Pin D9 (PWM-capable) for intensity control

---

## Software Implementation

### Architecture

```mermaid
graph TD
    A[Main Loop<br/>1 Hz / 1000ms] --> B[Read Sensors]
    B --> C[Check Environmental<br/>Alerts]
    C --> D{Priority Check}
    
    D -->|Highest| E[Temp/Humidity<br/>Abnormal?]
    D -->|Medium| F[Distance<br/>Detection]
    D -->|Lowest| G[Light Level<br/>Check]
    
    E --> H[Update Buzzer<br/>Priority System]
    F --> H
    
    E --> I[Update LEDs<br/>Priority System]
    G --> I
    
    H --> J[Print Status]
    I --> J
    J --> K[Timing Control]
    K --> A
    
    style A fill:#3498db,stroke:#333,color:#fff
    style D fill:#e67e22,stroke:#333,color:#fff
    style H fill:#e74c3c,stroke:#333,color:#fff
    style I fill:#27ae60,stroke:#333,color:#fff
```

### Code Organization

```
cs7470_disability_assisted_smart_hat/
├── cs7470_disability_assisted_smart_hat.ino  (~200 lines)
├── UltrasonicSensor.h / .cpp
├── PIRSensor.h / .cpp
├── TempHumiditySensor.h / .cpp
├── LightSensor.h / .cpp
├── BuzzerController.h / .cpp
├── VibrationMotor.h / .cpp
└── LEDController.h / .cpp
```

### Active Scenarios

1. **Ultrasonic → Buzzer**: Wall proximity (0-20cm: continuous, 21-50cm: fast, 51-100cm: slow)
2. **PIR → Vibration**: Human presence (3s pulse on detection)
3. **Light → LED**: Night visibility (red blink in dark, green in bright)

### Main File Structure

```cpp
// Pin definitions, thresholds
// Sensor/actuator objects
// SensorData struct
// Scenario enum

void setup() { /* Initialize components */ }

void loop() {
    SensorData sensors = readSensors();
    executeApplicationLogic(sensors);
    printStatus();
}

void executeApplicationLogic(const SensorData& sensors) {
    switch (scenario) {
        case SCENARIO_DISTANCE_TO_BUZZER: /* ... */ break;
        case SCENARIO_PIR_TO_VIBRATION: /* ... */ break;
        case SCENARIO_LIGHT_TO_LED: /* ... */ break;
    }
}
```
<!-- 
### Third-Party Libraries

```cpp
#include <DHT11.h>  // by Dhruba Saha
```

**Library Functions Used:**
- `dht11.readTemperatureHumidity(temp, humidity)` - Reads sensor data
- `DHT11::getErrorString(result)` - Error handling

**Standard Arduino Functions:**
- `pinMode()`, `digitalWrite()`, `digitalRead()`
- `analogRead()` - TEMT6000 light sensor
- `tone()`, `noTone()` - Passive buzzer control
- `millis()` - Non-blocking timing
- `pulseIn()` - HC-SR04 ultrasonic timing -->

### Key Parameters

| Parameter | Value | Purpose |
|-----------|-------|---------|
| **Main Loop** | 200ms (5 Hz) | Sensor reading rate |
| **DHT11 Interval** | 1000ms (1 Hz) | Sensor limitation |
| **Serial Output** | 1000ms (1 Hz) | Status monitoring |
| **Ultrasonic Samples** | 3 readings | Noise reduction |
| **Alert Duration** | 5000ms | Temp/humidity alerts |
| **LED Flash Rate** | 400ms (2.5 Hz) | Dark mode indicator |

---

## Application Logic

### Priority System

```mermaid
graph TB
    subgraph "Buzzer Priority"
        B1[1. Temperature Abnormal<br/>Two low beeps 400Hz]
        B2[2. Humidity Abnormal<br/>Three short beeps 1200Hz]
        B3[3. Distance NEAR 0-20cm<br/>Continuous 2000Hz]
        B4[4. Distance MIDDLE 21-50cm<br/>Fast beeps 1500Hz]
        B5[5. Distance FAR 51-100cm<br/>Slow beeps 1000Hz]
        B6[6. No Alert >100cm<br/>Silent]
        
        B1 --> B2 --> B3 --> B4 --> B5 --> B6
    end
    
    subgraph "Vibration (Haptic)"
        V1[PIR Human Detection<br/>Triple pulse pattern]
        V2[No Motion<br/>Off]
        
        V1 --> V2
    end
    
    subgraph "LED Priority"
        L1[1. Abnormal Temp/Humidity<br/>RED only]
        L2[2. Dark Environment<br/>FLASH both LEDs]
        L3[3. Normal Conditions<br/>GREEN only]
        
        L1 --> L2 --> L3
    end
    
    style B1 fill:#e74c3c,stroke:#333,color:#fff
    style B2 fill:#e67e22,stroke:#333,color:#fff
    style B3 fill:#c0392b,stroke:#333,color:#fff
    style V1 fill:#9b59b6,stroke:#333,color:#fff
    style V2 fill:#95a5a6,stroke:#333,color:#fff
    style L1 fill:#e74c3c,stroke:#333,color:#fff
    style L2 fill:#f39c12,stroke:#333,color:#fff
    style L3 fill:#27ae60,stroke:#333,color:#fff
```

### State Machine

```mermaid
stateDiagram-v2
    [*] --> Idle: System Start
    
    Idle --> ReadSensors: Every 200ms
    
    ReadSensors --> CheckTemp: Read Complete
    
    CheckTemp --> TempAlert: <10°C or >30°C
    CheckTemp --> CheckHumidity: Normal
    
    CheckHumidity --> HumidityAlert: <20% or >70%
    CheckHumidity --> CheckDistance: Normal
    
    CheckDistance --> NearAlert: 0-20cm
    CheckDistance --> MiddleAlert: 21-50cm
    CheckDistance --> FarAlert: 51-100cm
    CheckDistance --> NoAlert: >100cm
    
    TempAlert --> BuzzerTempPattern
    HumidityAlert --> BuzzerHumidityPattern
    NearAlert --> BuzzerContinuous
    MiddleAlert --> BuzzerFast
    FarAlert --> BuzzerSlow
    NoAlert --> BuzzerOff
    
    BuzzerTempPattern --> CheckLight
    BuzzerHumidityPattern --> CheckLight
    BuzzerContinuous --> CheckLight
    BuzzerFast --> CheckLight
    BuzzerSlow --> CheckLight
    BuzzerOff --> CheckLight
    
    CheckLight --> LEDRed: Temp/Hum Abnormal
    CheckLight --> LEDFlash: Dark (<50)
    CheckLight --> LEDGreen: Normal
    
    LEDRed --> OutputStatus
    LEDFlash --> OutputStatus
    LEDGreen --> OutputStatus
    
    OutputStatus --> Idle: Wait for next cycle
    
    note right of TempAlert
        Priority 1: Environmental
        5 second alert duration
    end note
    
    note right of NearAlert
        Priority 2: Distance
        Only if environment normal
    end note
    
    note right of LEDRed
        LED Priority:
        Abnormal > Dark > Normal
    end note
```

### Debug Serial Output

```
[5s] Dist:25cm | PIR: DETECTED | Light:512(NORMAL) | Temp:22°C(NORMAL) | Hum:45%(NORMAL) | Buzzer:MIDDLE | LED:GREEN
[6s] Dist:15cm | PIR: DETECTED | Light:30(DARK) | Temp:22°C(NORMAL) | Hum:45%(NORMAL) | Buzzer:NEAR | LED:FLASH_BOTH
[7s] Dist:0cm | PIR: NONE | Light:520(NORMAL) | Temp:32°C(HOT) | Hum:45%(NORMAL) | Buzzer:TEMP_ALERT | LED:RED
```

