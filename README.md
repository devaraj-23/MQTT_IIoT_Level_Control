# 🚀 MQTT-Based Industrial IoT (IIoT) Liquid Level Control System

## 📌 Overview
This project implements a **Real-Time Liquid Level Control System** using the **ESP32**, **MQTT protocol**, and **MATLAB/Simulink**. It demonstrates a high-performance closed-loop PID control system designed to maintain a precise water level in a tank, bridging the gap between embedded hardware and industrial-grade control software.

## ⚙️ System Architecture
The system follows a distributed control architecture:
* **Sensing:** Ultrasonic Sensor measures the real-time liquid level.
* **Edge Processing:** ESP32 handles sensor data acquisition and wireless communication.
* **Connectivity:** MQTT Protocol (Pub/Sub) ensures low-latency bidirectional data transfer.
* **Control Logic:** MATLAB/Simulink acts as the central controller, executing the PID algorithm.
* **Actuation:** The pump adjusts the inflow based on control signals to reach the desired setpoint.

---

## 🔄 Working Principle
1.  **Sense:** The Ultrasonic sensor measures the distance to the liquid surface.
2.  **Publish:** ESP32 calculates the level and publishes the value to an MQTT broker.
3.  **Process:** Simulink subscribes to the topic, compares the level against the **Setpoint**, and calculates the **Error**.
4.  **Control:** The **PID Controller** computes the required pump voltage/speed.
5.  **Feedback:** The control signal is sent back via MQTT to the ESP32 to drive the pump.

---

## 📁 Project Structure
```text
MQTT_IIoT_Level_Control/
│
├── ESP32_Code/
│   └── ESP32_Code.ino      # Firmware for sensor interfacing & MQTT client
│
├── ESP32toSimulink.slx     # Simulink model featuring the PID block
└── README.md               # Project documentation
```

## 🔧 Technologies & Tools
Hardware: ESP32 (Microcontroller), HC-SR04 (Ultrasonic Sensor), DC Pump.

Protocol: MQTT (Message Queuing Telemetry Transport).

Software: MATLAB/Simulink, Arduino IDE.

Control Theory: Proportional-Integral-Derivative (PID) Control.

## ✨ Key Features
Bidirectional Communication: Seamless IIoT integration between hardware and software.

Closed-Loop Precision: PID tuning ensures minimal overshoot and steady-state error.

Disturbance Rejection: Capable of maintaining levels despite outlet flow variations.

Real-time Visualization: Monitor level fluctuations live via Simulink scopes.
