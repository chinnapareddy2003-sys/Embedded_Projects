# Smart Industrial Risk Detection and Emergency Alert System

## 1. Project Overview

The **Smart Industrial Risk Detection and Emergency Alert System** is an embedded systems project developed using the LPC2129 ARM7 microcontroller.

The system monitors industrial safety conditions using four sensors: temperature, gas, flame, and vibration sensors. It detects abnormal conditions and activates LEDs and a buzzer to provide emergency alerts.

## 2. Hardware Components

- LPC2129 ARM7 Microcontroller
- Temperature Sensor (Analog)
- Gas Sensor (Analog)
- Flame Sensor (Digital)
- Vibration Sensor (Digital)
- LEDs
- Buzzer

## 3. Pin Configuration

| Component | Sensor Type | LPC2129 Pin |
|---|---|---|
| Temperature Sensor | Analog | ADC Channel 1 (AIN1) |
| Gas Sensor | Analog | ADC Channel 2 (AIN2) |
| Flame Sensor | Digital | P0.11 |
| Vibration Sensor | Digital | P0.10 |

## 4. Block Diagram

```mermaid
flowchart TD
    A["Temperature Sensor<br/>ADC Channel 1"]
    B["Gas Sensor<br/>ADC Channel 2"]
    C["Flame Sensor<br/>GPIO P0.11"]
    D["Vibration Sensor<br/>GPIO P0.10"]

    E["LPC2129 ARM7<br/>Microcontroller"]

    F["30 Sample Averaging<br/>Temperature"]
    G["Threshold Comparison<br/>Temperature > 40°C"]
    H["Risk Detection"]

    I["LED Indicators"]
    J["Buzzer"]
    K["UART0 Serial Monitor"]

    A --> E
    B --> E
    C --> E
    D --> E

    E --> F
    F --> G
    G --> H
    E --> H

    H --> I
    H --> J
    E --> K
```

## 5. Working Principle

1. The temperature and gas sensors provide analog signals to the LPC2129 ADC.
2. The flame and vibration sensors provide digital signals through GPIO pins.
3. The temperature sensor is sampled 30 times, and the average is calculated to reduce fluctuations and obtain stable readings.
4. The temperature is compared with the predefined threshold of 40°C.
5. The gas sensor reading is checked against its configured threshold.
6. Flame and vibration conditions are monitored through digital inputs.
7. When an abnormal condition is detected, the corresponding LED and buzzer are activated.
8. UART0 displays sensor readings and alert status on the serial terminal.

## 6. Key Features

- Real-time industrial safety monitoring.
- Analog sensor monitoring using ADC.
- Digital sensor monitoring using GPIO.
- 30-sample temperature averaging.
- Temperature threshold-based detection (40°C).
- Emergency alerts using LEDs and buzzer.
- UART0 serial communication for displaying sensor information.
- Timer interrupt-based monitoring.

## 7. Applications

- Industrial safety monitoring.
- Fire detection systems.
- Gas leakage detection.
- Machinery vibration monitoring.
- Industrial equipment protection.

## 8. Conclusion

This project provides a simple industrial safety monitoring solution using the LPC2129 microcontroller. By combining analog and digital sensors, the system detects potential industrial risks and provides emergency alerts to improve workplace safety.
