# 4WD Voice-Controlled Wi-Fi Robot Car

A dual-microcontroller 4WD Voice-Controlled Wi-Fi Robot Car powered by an **Arduino Uno R3**, **ESP8266 NodeMCU**, **L298N Motor Driver**, **LM2596 5V Buck Converter**, and a **16x2 Character LCD**.

## Features
- **Browser-Based Voice Control:** Uses the Web Speech API directly from Google Chrome over local Wi-Fi—no third-party cloud keys or paid apps required.
- **Dynamic PWM Speed Control:** Adjust motor speed (`0–255`) via slider or spoken command (`"Set speed to 170"`).
- **Real-Time 16x2 LCD Telemetry:** Displays active motion status and current PWM speed level.
- **Interactive Web Blueprint & Simulator:** Included in `index.html` for GitHub Pages deployment.

## Hardware Pinout

| Component | Pin | Arduino Uno R3 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **ESP8266 NodeMCU** | `D6` (GPIO12 TX) | **Pin `2`** (`SoftSerial RX`) | 9600 baud serial link |
| **L298N Driver** | `ENA` / `ENB` | **Pins `5` & `6`** (`PWM`) | Remove jumper caps for speed control |
| **L298N Driver** | `IN1` – `IN4` | **Pins `7`, `8`, `9`, `10`** | H-Bridge direction inputs |
| **16x2 LCD (4-bit)** | `RS`, `E` | **Pins `A0`, `A1`** | Control lines |
| **16x2 LCD (4-bit)** | `DB4` – `DB7` | **Pins `A2`, `A3`, `A4`, `A5`** | Data lines (`VSS`, `VEE`, `RW`, `LED-` → `GND`) |

## Operating Procedure
1. Place the robot car on a flat surface and turn on a **2.4 GHz Personal Hotspot** on your phone.
2. Flip the **Master Rocker Switch** on the chassis to **ON** and verify the 16x2 LCD displays `VOICE BOT READY`.
3. Wait 5–10 seconds for the ESP8266 module to connect to your hotspot and check its assigned IPv4 address.
4. Open **Google Chrome** on your phone and visit `http://<ESP_IP_ADDRESS>` (add `http://<ESP_IP_ADDRESS>` to `chrome://flags/#unsafely-treat-insecure-origin-as-secure` to unlock the microphone on local HTTP).
5. Set the **PWM Speed Slider** to `160–180`, tap **Tap & Speak Command**, and say **"Move forward"**, **"Go backward"**, **"Turn left"**, **"Turn right"**, or **"Stop"**.
6. Say **"Stop"** and turn the **Master Rocker Switch** to **OFF** when finished.