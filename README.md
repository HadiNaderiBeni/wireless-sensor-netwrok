# Wireless Multi-Node Sensor Data Acquisition using Arduino, ESP8266, and MATLAB

This repository contains a wireless sensor data acquisition project using Arduino-compatible boards, ESP8266 Wi-Fi communication, and MATLAB. The system consists of two sensor nodes that collect different types of data and transmit them wirelessly to a MATLAB TCP server.

The project demonstrates how embedded sensor nodes can be used to collect motion and environmental data and send them to a computer for monitoring, logging, and analysis.

---

## Project Overview

The system includes two separate nodes:

1. **Motion Sensor Node**

   * Uses an MPU6050 inertial measurement unit.
   * Measures accelerometer and gyroscope data.
   * Sends motion data to MATLAB through an ESP8266 Wi-Fi module.

2. **Environmental Sensor Node**

   * Uses a DHT11 temperature and humidity sensor.
   * Uses an LDR light sensor.
   * Sends environmental data to MATLAB through an ESP8266 Wi-Fi module.

Both nodes format the sensor readings as comma-separated values and send them over a TCP connection to a MATLAB server running on a PC.

---

## System Architecture

```text
+------------------------+          Wi-Fi/TCP          +-------------------+
| Motion Sensor Node     |  -------------------------> | MATLAB TCP Server |
| MPU6050 + ESP8266      |                             | PC Data Logger    |
+------------------------+                             +-------------------+

+------------------------+          Wi-Fi/TCP          +-------------------+
| Environmental Node     |  -------------------------> | MATLAB TCP Server |
| DHT11 + LDR + ESP8266  |                             | PC Data Logger    |
+------------------------+                             +-------------------+
```

---

## Sensor Nodes

### 1. Motion Sensor Node

File:

```text
stmnode.ino
```

This node reads raw accelerometer and gyroscope data from an MPU6050 sensor using the I2C protocol.

The transmitted data format is:

```text
timestamp,accelX,accelY,accelZ,gyroX,gyroY,gyroZ
```

where:

* `timestamp` is the elapsed time in milliseconds
* `accelX`, `accelY`, `accelZ` are raw accelerometer measurements
* `gyroX`, `gyroY`, `gyroZ` are raw gyroscope measurements

The MPU6050 is accessed at the I2C address:

```text
0x68
```

The code wakes up the MPU6050 by writing to register:

```text
0x6B
```

Then it reads 14 bytes starting from register:

```text
0x3B
```

This includes accelerometer data, temperature data, and gyroscope data. The temperature bytes are skipped in this implementation.

---

### 2. Environmental Sensor Node

File:

```text
unonode.ino
```

This node reads temperature and humidity from a DHT11 sensor and light intensity from an LDR connected to an analog input.

The transmitted data format is:

```text
timestamp,temperature,humidity,ldrValue
```

where:

* `timestamp` is the elapsed time in milliseconds
* `temperature` is measured in degrees Celsius
* `humidity` is measured as relative humidity percentage
* `ldrValue` is the analog reading from the LDR

The DHT11 data pin is connected to:

```text
D2
```

The LDR is connected to:

```text
A0
```

---

## Hardware Requirements

### Motion Sensor Node

* Arduino-compatible board with hardware serial support
* MPU6050 accelerometer and gyroscope module
* ESP8266 Wi-Fi module
* Jumper wires
* Breadboard
* Power supply

### Environmental Sensor Node

* Arduino-compatible board with hardware serial support
* DHT11 temperature and humidity sensor
* LDR light sensor
* Resistor for LDR voltage divider
* ESP8266 Wi-Fi module
* Jumper wires
* Breadboard
* Power supply

### Receiver Side

* PC running MATLAB
* Wi-Fi network
* MATLAB TCP server script

---

## Important Board Note

The uploaded Arduino sketches use:

```cpp
Serial1.begin(115200);
```

This means the board must support `Serial1`.

Suitable boards include:

* Arduino Mega
* Arduino Leonardo
* Arduino Micro
* STM32-based Arduino-compatible boards
* Other boards with at least one extra hardware UART

A standard Arduino Uno does not have `Serial1`. If using an Arduino Uno, the code should be modified to use `SoftwareSerial` for ESP8266 communication.

---

## ESP8266 Communication

Both nodes communicate with the ESP8266 using AT commands.

The main AT commands used are:

```text
AT
AT+CWJAP="YourSSID","YourPassword"
AT+CIPSTART="TCP","MATLAB_PC_IP",5000
AT+CIPSEND=dataLength
AT+CIPCLOSE
```

The ESP8266 connects to a Wi-Fi network and opens a TCP connection to the MATLAB server.

Before running the system, replace the following values in the code:

```text
YourSSID
YourPassword
192.168.x.x
```

with the actual Wi-Fi name, Wi-Fi password, and MATLAB PC IP address.

---

## MATLAB Server

The MATLAB PC acts as a TCP server. The Arduino nodes act as TCP clients and send data to MATLAB.

The server should listen on port:

```text
5000
```

The received data can be logged, plotted, or processed in MATLAB.

Example received data from the motion node:

```text
1250,1024,-120,15800,20,-45,10
```

Example received data from the environmental node:

```text
1500,24.00,45.00,683
```

---

## Sampling Rates

The motion sensor node includes:

```cpp
delay(10);
```

which corresponds approximately to a 100 Hz loop delay. However, because the code reconnects to Wi-Fi and opens a new TCP connection inside every loop, the practical sampling rate will be much lower.

The environmental sensor node includes:

```cpp
delay(1000);
```

which corresponds approximately to a 1 Hz measurement interval.

---

## Current Implementation Notes

In the current implementation, each loop performs the following steps:

1. Read sensor data.
2. Format the data as a CSV string.
3. Connect to Wi-Fi.
4. Open a TCP connection to MATLAB.
5. Send the data.
6. Close the TCP connection.
7. Wait before the next measurement.

This structure is simple and useful for demonstration, but it is not the most efficient method for high-speed data transmission.

For better performance, the Wi-Fi connection should be established once in `setup()`, and the TCP connection should be kept open or reconnected only when needed.

---

## Repository Structure

```text
wireless-sensor-nodes-matlab/
│
├── README.md
│
├── arduino/
│   ├── stmnode.ino
│   └── unonode.ino
│
├── matlab/
│   └── tcp_server_logger.m
│
├── results/
│   ├── sensor_logs/
│   └── plots/
│
└── docs/
    └── project_notes.pdf
```

---

## Files Description

| File                  | Description                                                                                     |
| --------------------- | ----------------------------------------------------------------------------------------------- |
| `stmnode.ino`         | Reads MPU6050 accelerometer and gyroscope data and sends it to MATLAB through ESP8266           |
| `unonode.ino`         | Reads DHT11 temperature/humidity data and LDR light data and sends it to MATLAB through ESP8266 |
| `tcp_server_logger.m` | MATLAB script for receiving and logging TCP data                                                |
| `README.md`           | Project documentation                                                                           |

---

## Applications

This project can be used for:

* wireless sensor networks
* Internet of Things experiments
* environmental monitoring
* motion data acquisition
* MATLAB-based sensor logging
* embedded systems education
* sensor fusion studies
* real-time monitoring experiments

---

## Possible Improvements

Future improvements may include:

* keeping the Wi-Fi connection active instead of reconnecting every loop
* using persistent TCP connections
* adding node IDs to distinguish sensor nodes
* adding error handling for failed Wi-Fi or TCP connections
* adding timestamps from MATLAB for synchronized logging
* converting raw MPU6050 data to physical units
* adding calibration for the accelerometer and gyroscope
* using MQTT instead of raw TCP
* plotting live data in MATLAB
* saving received data to CSV files
* using `SoftwareSerial` for Arduino Uno compatibility

---

## Example Data Format

### Motion Node

```text
timestamp,accelX,accelY,accelZ,gyroX,gyroY,gyroZ
```

Example:

```text
1025,340,-128,15860,25,-11,4
```

### Environmental Node

```text
timestamp,temperature,humidity,ldrValue
```

Example:

```text
2040,23.50,48.00,721
```

---

## Software and Libraries

### Arduino Libraries

The following libraries are used:

```cpp
#include <Wire.h>
#include <DHT.h>
```

* `Wire.h` is used for I2C communication with the MPU6050.
* `DHT.h` is used for reading the DHT11 temperature and humidity sensor.

### Software Tools

* Arduino IDE
* MATLAB
* ESP8266 AT firmware
* Serial Monitor
* Wi-Fi router or hotspot

---

## Keywords

Arduino, STM32, ESP8266, MATLAB, TCP communication, wireless sensor network, MPU6050, DHT11, LDR, sensor data acquisition, IoT, embedded systems, real-time monitoring.

---

## Author

**Hadi Naderi Beni**
Master's Student in Control and Robotics Engineering
University of Padova
