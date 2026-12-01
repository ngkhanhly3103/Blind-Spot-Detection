# Blind-Spot Detection System

An AVR-based blind-spot detection system using two ultrasonic sensors to detect nearby obstacles and provide visual warnings.

## 1. Hardware Design

### 1.1. Schematic Diagram

The circuit schematic illustrates the connections between the microcontroller, ultrasonic sensors, LCD display, and LED indicators.

\<p align="center">   \<img src="images/schematic.png" width="750"> \</p>

### 1.2. PCB Layout

The PCB layout shows the component placement and routing design of the system.

\<p align="center">
&#x20; \<img src="images/layout.png" width="750">
\</p>

### 1.3. Hardware Implementation

The assembled hardware prototype of the blind-spot detection system.

\<p align="center">
&#x20; \<img src="images/breadboard.png" width="600">
\</p>

## 2. Hardware Components

- Microcontroller: ATmega328P
- Ultrasonic Sensors: HC-SR04 × 2
- LCD Display: 16×2
- LEDs: Warning indicators

## 3. Software Implementation

- Language: Embedded C++
- Compiler: AVR-G++
- Build System: GNU Make
- Development Environment: Visual Studio Code

### Project Structure

```text
Blind-Spot-Detection/
├── images/
├── inc/
│   ├── lcd.h
│   └── sensor.h
├── source/
│   ├── main.cpp
│   ├── lcd.cpp
│   └── sensor.cpp
├── Makefile
└── README.md
```

## 4. Build Instructions

Build the firmware:

```bash
make
```

Clean build files:

```bash
make clean
```

The generated HEX file is located at `build/main.hex`.
## 5. Advantages and Limitations

### Advantages
- Low-cost implementation with affordable components.
- Simple installation and ease of use.
- Operates in both daytime and nighttime conditions.

### Limitations
- Reliable distance measurement is limited to approximately 2–3 meters.
- The ultrasonic sensors have a relatively narrow detection angle, resulting in limited scanning coverage.
