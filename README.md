# 🍳 Smart Cooker

A dual-Arduino cooking timer and temperature simulator built in TinkerCAD. Developed as a first-year university project at Birmingham City University.

The system simulates a smart cooker that lets you set a cooking time and gas mark, displays live temperature and countdown on an LCD, and alerts you with a buzzer melody and LED indicators when cooking is done.

---

## 📸 Circuit Preview

![Smart Cooker Circuit](circuit.png)

---

## How It Works

Two Arduino UNOs communicate over Serial. The sensor Arduino reads a potentiometer to simulate a gas mark (1–9) and calculates a corresponding temperature, sending both values every second to the controller Arduino. The controller Arduino handles the user interface — displaying data on a 16x2 LCD, managing a countdown timer via three buttons, and driving LEDs and a buzzer to indicate cooking status.

---

## Features

- Gas mark simulation (1–9) via potentiometer
- Temperature calculated from gas mark (`gasMark × 25 + 100°C`)
- 16x2 LCD showing live gas mark, temperature, and countdown
- Set cook time in minutes using `+` / `-` buttons (1–120 min)
- Start / stop cooking with a single button
- Red LED brightness scales with gas mark (stove simulation)
- Green / yellow LEDs indicate idle vs cooking state
- Buzzer plays a melody when cooking is complete
- Serial communication between both Arduinos (`TEMP:`, `GAS:`, `COOK:` protocol)

---

## Components

| Component | Quantity |
|---|---|
| Arduino UNO | 2 |
| 16x2 LCD Display | 1 |
| Potentiometer | 2 |
| Push Buttons | 3 |
| Buzzer | 1 |
| LED (Green) | 1 |
| LED (Yellow) | 1 |
| LED (Red) | 1 |
| Resistors | As needed |
| Breadboard | 2 |
| Jumper Wires | Multiple |

---

## Code

| File | Arduino | Role |
|---|---|---|
| `controller.ino` | Arduino 1 (top) | LCD, buttons, buzzer, LEDs, receives serial data |
| `sensor.ino` | Arduino 2 (bottom) | Potentiometer input, sends temperature and gas mark over serial |

**Language:** C++ (Arduino)

---

## Pin Reference

### Controller Arduino (Arduino 1)

| Pin | Component |
|---|---|
| 12, 11, 5, 4, 3, 2 | LCD (RS, EN, D4, D5, D6, D7) |
| A0 | Button + |
| A1 | Button Start/Stop |
| A2 | Button − |
| 6 | Buzzer |
| 8 | LED Green |
| 9 | LED Yellow |
| 10 | LED Red (PWM) |

### Sensor Arduino (Arduino 2)

| Pin | Component |
|---|---|
| A1 | Potentiometer (gas mark input) |
| TX | Serial out to Arduino 1 RX |

---

## Serial Protocol

The sensor Arduino sends data in the following format every 1000ms:

```
TEMP:250.0,GAS:6,COOK:0
```

The controller Arduino parses this string to extract temperature and gas mark values for display.

---

## 🔗 Links

- 🔗 [https://www.tinkercad.com/things/eE4FmyL5sOB-smart-cooker]
- 💻 [https://github.com/HoussamAM/Smart-Cooker]
- 📁 `circuit.brd` — TinkerCAD circuit export, open with Eagle or Autodesk Fusion 360 
---

## Context

Built as a first-year project at Birmingham City University (BCU) to demonstrate dual-Arduino communication, real-time input handling, and hardware simulation using TinkerCAD.
