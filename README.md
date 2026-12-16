# Smart-Helmet
# SMART SAFETY HELMET WITH WIRELESS VEHICLE CONTROL

## 1. Project Overview

The Smart Safety Helmet is an IoT-based safety project designed to improve rider safety by checking whether the rider is wearing a helmet and monitoring gas/alcohol vapour levels.

The system uses two ESP32 boards to communicate wirelessly using ESP-NOW. One ESP32 is installed on the helmet, and the other is installed on the bike side.

When the helmet is worn and the gas sensor reading is below the configured threshold, the system sends an ON command to the bike side. Otherwise, it sends an OFF command.

An Arduino Uno controls a relay, which switches a small DC motor used as a demonstration of vehicle control.

The project also includes a solar charging system as a planned power-support feature.

---

## 2. Main Objectives

- Detect whether the helmet is being worn.
- Monitor gas and alcohol vapour using an MQ-2 sensor.
- Provide visual indication using an LED.
- Provide an audible warning using a buzzer.
- Communicate wirelessly between the helmet and bike.
- Control a demonstration DC motor using a relay.
- Explore solar energy as a power source.

---

## 3. Components Used

| Component | Purpose |
|---|---|
| ESP32 (Helmet side) | Reads sensor values and sends wireless commands |
| ESP32 (Bike side) | Receives wireless commands |
| FSR-402 pressure sensor | Detects pressure from helmet wearing |
| MQ-2 gas sensor | Detects combustible gases and responds to some alcohol vapours |
| LED | Visual status indication |
| Buzzer | Audible warning |
| Arduino Uno | Controls the relay |
| Relay module | Switches the DC motor power |
| Small DC motor | Represents the vehicle motor in the demonstration |
| Solar panel | Converts sunlight into electrical energy |
| Solar charging board | Manages battery charging, subject to board compatibility |
| Rechargeable battery | Stores electrical energy |
| LM2596 buck converter | Reduces DC voltage to a suitable output |
| Resistors | Voltage division and LED current limiting |
| Connecting wires | Electrical connections |

---

## 4. System Architecture

The project has two main sections.

### A. Helmet Section

Components:
- ESP32
- FSR-402 pressure sensor
- MQ-2 gas sensor
- LED
- Buzzer

Working:
1. The FSR sensor checks whether pressure is applied.
2. The MQ-2 sensor measures gas concentration-related readings.
3. The ESP32 processes both sensor readings.
4. The LED indicates the system status.
5. The buzzer provides an audible warning during an unsafe condition or shutdown countdown.
6. The ESP32 sends a wireless command to the bike-side ESP32.

### B. Bike Section

Components:
- ESP32
- Arduino Uno
- Relay module
- Small DC motor

Working:
1. The bike-side ESP32 receives the wireless command.
2. It sends the command to the Arduino Uno through serial communication.
3. The Arduino controls the relay.
4. The relay switches the demonstration DC motor ON or OFF.

---

## 5. Circuit Connections

### A. Helmet ESP32 Connections

| Component | ESP32 Pin |
|---|---|
| FSR-402 sensor | GPIO 34 |
| MQ-2 analog output (AO) | GPIO 35 |
| LED positive through 220Ω resistor | GPIO 18 |
| Buzzer positive | GPIO 19 |
| Sensor and buzzer ground | GND |
| FSR supply | 3.3V |
| MQ-2 VCC | VIN / 5V |

**FSR connection:**
- ESP32 3.3V → FSR terminal 1.
- FSR terminal 2 → GPIO 34.
- 10kΩ resistor → between GPIO 34 and GND.

**MQ-2 connection:**
- VCC → 5V.
- GND → GND.
- AO → 10kΩ series resistor → GPIO 35.
- GPIO 35 → 10kΩ resistor → GND.
- DO is not used.

The two 10kΩ resistors form a voltage divider to protect the ESP32 ADC input.

**LED connection:**
- GPIO 18 → 220Ω resistor → LED long leg.
- LED short leg → GND.

**Buzzer connection:**
- GPIO 19 → buzzer positive.
- Buzzer negative → GND.

Use a suitable transistor driver if the buzzer requires 5V or more current than the ESP32 GPIO can supply.

### B. Bike ESP32 to Arduino Uno

| Bike ESP32 | Arduino Uno |
|---|---|
| GPIO 17 (TX2) | D10 (RX) |
| GND | GND |

The Uno's TX connection is not connected to the ESP32 RX in this arrangement.

### C. Arduino Uno to Relay

| Relay Module | Arduino Uno |
|---|---|
| IN | D7 |
| VCC | 5V |
| GND | GND |

### D. Relay to DC Motor

| Connection | Wiring |
|---|---|
| Motor battery positive | Relay COM |
| Relay NO | Motor positive |
| Motor negative | Motor battery negative |
| Relay NC | Not connected |

The relay used in this project is assumed to be active-LOW:
- LOW = Relay ON.
- HIGH = Relay OFF.

Verify this with your relay module.

---

## 6. Wireless Communication

The two ESP32 boards communicate using **ESP-NOW**.

Advantages:
- No Wi-Fi router is required.
- No internet connection is required.
- Direct communication between ESP32 boards.
- Suitable for short-range wireless communication.

**Bike ESP32 MAC Address:**

`30:76:F5:94:C9:00`

The helmet ESP32 uses this MAC address to send commands to the bike ESP32.

Commands:
- `1` = Motor ON.
- `0` = Motor OFF.

---

## 7. Software Requirements

- Visual Studio Code
- Arduino IDE or PlatformIO
- ESP32 board support package
- Arduino Uno board support
- USB cables
- ESP32 and Arduino libraries

### Programming Language

C++ using the Arduino framework.

### Suggested Project File Structure

```text
Smart-Helmet/
│
├── README.md
│
├── Helmet/
│   └── helmet_sender.ino
│
├── Bike/
│   └── bike_receiver.ino
│
└── Arduino/
    └── arduino_relay.ino
```

If using PlatformIO, the main source file is normally named `src/main.cpp`.

---

## 8. Working Logic

The system checks two main conditions:

1. Helmet pressure must be detected.
2. Gas sensor reading must be below the configured threshold.

The motor is allowed to turn ON only when both conditions are satisfied.

### Pressure Sensor Thresholds

| Pressure Reading | Behaviour |
|---|---|
| Below 2000 | Helmet not detected |
| 2000–2499 | Maintains previous pressure state |
| 2500 or above | Helmet detected |

The two thresholds provide hysteresis to reduce unwanted switching.

### Gas Sensor Threshold

The MQ-2 threshold is configured in the ESP32 program.

The threshold must be calibrated using actual sensor readings. It is not a certified alcohol or impairment measurement.

### Shutdown Delay

The optional modified program includes a 10-second shutdown delay:
- When an unsafe condition occurs, the buzzer warns the user.
- A 10-second countdown starts.
- If the condition remains unsafe, an OFF command is sent.
- If the safe condition returns before the countdown ends, the countdown is cancelled.

This delay is only for the stationary demonstration. It must not be used to keep a real motorcycle operating after an unsafe condition.

---

## 9. Solar Power System

The project also explores solar power.

Main components:
- Solar panel
- Solar charging board
- Rechargeable battery
- LM2596 buck converter

Intended power flow:

Solar Panel → Solar Charging Board → Compatible Battery → Voltage Regulator → ESP32 Power Input.

**Important:** The exact solar charger and battery compatibility must be verified before connecting them. The three-cell battery holder's series/parallel arrangement is not yet confirmed. Do not connect it to a single-cell charger unless compatibility is established.

The LM2596 is a buck converter, so its output voltage must be checked and adjusted before connecting the ESP32.

---

## 10. Advantages of the Project

- Combines helmet-wearing detection and gas sensing.
- Uses wireless communication between helmet and bike.
- Does not require a Wi-Fi router for ESP-NOW communication.
- Provides both visual and audible indications.
- Uses a separate controller for relay operation.
- Includes an option to explore solar-powered operation.
- Demonstrates embedded systems, wireless communication, and automation in one project.

---

## 11. Limitations

- The MQ-2 sensor cannot accurately measure blood alcohol concentration or determine whether a person is fit to ride.
- Gas sensor readings can vary with temperature, humidity, warm-up time, and other gases.
- FSR pressure detection depends on sensor placement and mechanical pressure.
- Wireless communication can be interrupted.
- The current implementation is a prototype and does not include GPS or accident detection.
- A communication-loss failsafe and other vehicle-grade safety features are still needed.

---

## 12. Future Improvements

- Add a reliable communication-loss failsafe.
- Improve sensor calibration.
- Add a GPS module for location tracking.
- Add accident detection using an appropriate motion sensor.
- Improve battery monitoring and solar power management.
- Develop a compact PCB for the helmet and bike units.
- Add a display to show sensor status.
- Improve weather protection and mechanical design.

---

## 13. Safety Precautions

- This is an educational prototype, not a certified motorcycle safety system.
- Test the relay only with a small, low-voltage DC motor.
- Never connect this prototype directly to a real motorcycle ignition or starter circuit.
- Disconnect motor power before changing wiring.
- Never apply more than 3.3V to an ESP32 GPIO input.
- Check power supply polarity and voltage before connecting components.
- Do not connect an unverified battery pack to the solar charger.
- Do not expose the MQ-2 sensor to open flames or liquid alcohol.

---

## 14. Conclusion

The Smart Safety Helmet project demonstrates how sensors, microcontrollers, wireless communication, and relay-based control can be integrated into a single safety-oriented prototype.

The helmet-side ESP32 monitors pressure and gas sensor readings and communicates with the bike-side ESP32 using ESP-NOW. The bike-side ESP32 sends commands to an Arduino Uno, which controls a relay and a small DC motor.

The project provides practical experience in IoT, embedded programming, electronics, wireless communication, and renewable-energy integration.

**Project Name:** Smart Safety Helmet with Wireless Vehicle Control  
**Platform:** ESP32 + Arduino Uno  
**Programming Language:** C++  
**Wireless Technology:** ESP-NOW  
**Project Type:** IoT / Embedded Systems / Safety Prototype
