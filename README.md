# University of Split  
## Faculty of Science  
### Department of Informatics  

# **Design and Implementation of a Prototype for Microclimate Management in Mushroom Cultivation**  
### Bachelor's Thesis  
**Author:** Nikola Vidović  
**Supervisor:** Assoc. Prof. Dr. Sc. Goran Zaharija  
**Date:** September 2025  

---


## Abstract

An automated system for microclimate regulation in mushroom cultivation was developed using the Arduino microcontroller platform. The system integrates sensors for temperature, humidity, and gas detection (DHT11, MQ135), along with actuators for humidification, cooling, ventilation, lighting, and mechanical manipulation via a servo motor. A 16x2 LCD display provides real-time environmental data and indicates the active cultivation phase. Testing confirmed high reliability in humidity regulation, while temperature control was limited due to the low cooling capacity of the Peltier module under ambient conditions of 30 ℃. Ventilation was successfully triggered during simulated CO₂ increases, although the MQ135 sensor showed limited precision. A heating element was not included, as test conditions did not require additional heating. It is recommended to replace the DHT11 with the more accurate DHT22, and the MQ135 with a calibrated CO₂ sensor. The system is modular, functional, and ready for further upgrades.

**Keywords:** oyster mushroom, Pleurotus ostreatus, Arduino, microclimate, prototype

---

## Table of Contents

1. [Introduction](#1-introduction)  
2. [Topic Elaboration](#2-topic-elaboration)  
   - Biology of Pleurotus ostreatus  
   - Microclimatic Conditions  
   - Optimal Conditions by Growth Phase  
   - Existing Solutions  
   - Arduino in Agriculture  
3. [Materials and Methods](#3-materials-and-methods)  
   - Sensor Selection  
   - Actuator System  
   - Microcontroller and Power Supply  
   - Visual Output  
   - Control Algorithm  
4. [Results and Discussion](#4-results-and-discussion)  
5. [Conclusion](#5-conclusion)  
6. [References](#6-references)  
7. [Appendices](#7-appendices)  

---

## 1. Introduction

### Context and Motivation

Modern agriculture faces challenges such as population growth, climate change, and the need for sustainable food production. Mushroom cultivation offers ecological and nutritional benefits, especially Pleurotus ostreatus, which ranks second globally in commercial production. It is rich in proteins, fibers, vitamins, minerals, and bioactive compounds with antioxidant, antitumor, and immunomodulatory properties. Its ability to grow on agricultural waste supports circular economy principles.

### Technical Challenge

Successful mushroom cultivation requires precise control of microclimatic parameters: temperature, humidity, CO₂ concentration, and light. Each growth phase demands specific conditions. Manual control leads to inconsistent results and increased contamination risk. Professional climate systems are costly and inaccessible to small growers. Thus, there is a need for an affordable, modular, and adaptable automated system based on open technologies and low-cost components.

### Literature Review and Search Methodology

Scientific sources were collected via Google Scholar and Google Search in August and September 2025 using keywords such as “Pleurotus ostreatus nutrients,” “mushroom cultivation IoT,” and “circular economy.” Only peer-reviewed and institutionally published sources were selected, forming a robust scientific foundation for defining optimal conditions and control algorithms.

### Objective

The goal is to design, implement, and evaluate a functional prototype of an affordable automated microclimate control system for oyster mushroom cultivation using Arduino. Specific objectives include:

1. Selection and integration of sensors (temperature, humidity, CO₂, light) and actuators (fans, humidifiers, coolers, LED lighting).  
2. Development of a phase-oriented control algorithm based on scientific parameters.  
3. Construction of a physical prototype including a cultivation chamber and control unit.  
4. Evaluation of technical feasibility and cost, with recommendations for future improvements.

### 2.6 Arduino Microcontroller and Control Logic

#### 2.6.1 Component Wiring Diagram

The system components are grouped and connected as follows:

- **Sensors**:  
  - DHT11 connected to a digital pin for temperature and humidity  
  - MQ135 connected to an analog pin for gas detection  

- **Relay Modules**:  
  - Assigned to digital pins for controlling the humidifier, fan, LED lighting, and Peltier module  

- **Servo Motor**:  
  - Controlled via PWM signal from a dedicated digital pin  

- **LED Strip**:  
  - Powered through a relay, activated based on growth phase  

- **LCD Display**:  
  - Communicates via I2C protocol, reducing pin usage  

- **Power Supply**:  
  - 12 V external source for actuators  
  - USB power for Arduino board  

#### 2.6.2 Phase-Based Control Algorithm

The control algorithm dynamically adjusts environmental parameters based on the current growth phase of Pleurotus ostreatus. Each phase (colonization, pinning, fruiting, resting) has predefined thresholds for temperature, humidity, CO₂, and light. Sensor readings are continuously monitored, and actuators are triggered accordingly to maintain optimal conditions.

#### 2.6.3 Software Development

The software was developed using the Arduino IDE. Key libraries include:

- `DHT.h` for temperature and humidity  
- `LiquidCrystal_I2C.h` for LCD output  
- `Servo.h` for motor control  

The code is modular, with separate functions for each phase and actuator. Manual phase selection is enabled via a push-button interface, allowing users to override automatic scheduling.

---

## 3. Results and Discussion

### 3.1 System Testing Overview

The system was tested in a controlled environment simulating mushroom cultivation conditions. Each subsystem was evaluated for responsiveness, stability, and accuracy.

### 3.2 Humidity Regulation

The piezoelectric humidifier maintained relative humidity within the target range (90–95%) during colonization and initiation phases. The DHT11 sensor provided sufficient feedback for reliable activation, although occasional lag in response time was observed.

### 3.3 Temperature Regulation

The Peltier module was able to reduce temperature by 2–3 ℃ under moderate ambient conditions. However, its cooling capacity was insufficient at 30 ℃, highlighting the need for more powerful cooling solutions or supplemental ventilation.

### 3.4 Gas Detection and Ventilation

The MQ135 sensor successfully detected increased gas concentrations, triggering ventilation. However, due to its lack of CO₂-specific calibration, the readings were indicative rather than precise. Ventilation effectively reduced gas saturation and stabilized conditions.

### 3.5 Mechanical Manipulation and Servo Control

The servo motor reliably executed door movements based on phase transitions. PWM control allowed precise positioning, and the motor remained stable under repeated cycles.

### 3.6 Sensor Accuracy and Stability

- **DHT11**: Acceptable for humidity, limited for temperature  
- **MQ135**: Useful for trend detection, not for ppm quantification  
- **LCD Display**: Clear and responsive, suitable for real-time monitoring  

### 3.7 Phase Logic Analysis

The phase-based algorithm proved effective in maintaining distinct environmental profiles for each growth stage. Manual override allowed flexibility, and the system adapted well to simulated transitions.

### 3.8 Limitations and Recommendations

- **Cooling**: Replace Peltier with active fan-based cooling or thermoelectric modules with higher capacity  
- **Sensors**: Upgrade DHT11 to DHT22 or BME280; replace MQ135 with MH-Z19 or SCD30 for accurate CO₂ readings  
- **Scalability**: Consider modular expansion for larger chambers  
- **Power Management**: Integrate voltage regulation and battery backup for reliability  

---

## 4. Conclusion

This thesis demonstrates the feasibility of designing and implementing a functional, affordable, and modular system for microclimate control in mushroom cultivation using the Arduino platform. The system successfully integrates sensors and actuators to regulate key environmental parameters across different growth phases of Pleurotus ostreatus.

Key findings include:

- Reliable humidity regulation using a piezoelectric humidifier and DHT11 sensor  
- Limited temperature control due to the low cooling capacity of the Peltier module  
- Effective ventilation triggered by gas detection, though MQ135 lacks CO₂-specific calibration  
- Modular architecture and phase-based control logic enable adaptability and future upgrades  

Recommendations for improvement:

- Replace DHT11 with DHT22 or BME280 for better accuracy  
- Use calibrated CO₂ sensors such as MH-Z19 or SCD30  
- Enhance cooling with active fan systems or higher-capacity thermoelectric modules  
- Expand system scalability for larger cultivation setups  

The project confirms that open-source technologies and low-cost components can be used to build intelligent agricultural systems, making this know-how accessible to hobbyists, small producers, and researchers worldwide.


