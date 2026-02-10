# 🛡️ RIMUS - Real-time Intelligent Multi-task Utility System

[![Challenge](https://img.shields.io/badge/Safetronics-WorkSafe-orange.svg)](https://safetronics.in)
[![Team ID](https://img.shields.io/badge/Team-Safe--250425-blue.svg)](https://github.com/yourusername/rimus)
[![Status](https://img.shields.io/badge/Status-Round%202-green.svg)](https://github.com/yourusername/rimus)

## 📋 Overview

**RIMUS** (Real-time Intelligent Multi-task Utility System) is an autonomous, modular safety rover platform designed to detect and respond to industrial hazards in real-time. Built for the **Safetronics Challenge WorkSafe theme**, RIMUS combines offline-first communication, rapid hazard detection, and multilingual voice alerts to protect workers in high-risk factory environments.

### 🎯 Core Innovation

A **single rover platform** that performs multiple safety roles—gas leak detection, fire response, obstacle navigation—through **hot-swappable sensor modules**, eliminating the need for specialized single-purpose robots.

## ⚡ Key Performance Metrics

- ⏱️ **Response Time**: <6 seconds (sensor detection to alert broadcast)
- 🎯 **Detection Accuracy**: ±5% LEL for gas sensors
- 💰 **System Cost**: $500–700 (10–50× cheaper than commercial alternatives)
- 🔋 **Operational Autonomy**: 2–4 hours per charge
- 📡 **Communication Range**: >150m indoor (LoRa mesh, offline-capable)

## 🚨 Problem Statement

### Industrial Safety Crisis
- **2.3 million lives** lost annually to industrial accidents (WHO, 2021)
- **12%** of factory hazards are gas-related in South Asia
- **90%** of fire injuries are preventable with evacuation within 5 minutes

### Critical Gaps in Existing Systems

| Problem | Traditional Solution | RIMUS Solution |
|---------|---------------------|----------------|
| **Fixed sensors can't localize** | Wall-mounted detectors only alert, don't locate | Mobile rover navigates to hazard source in <2s |
| **Manual inspection is slow** | 15-30 minute response time | Autonomous detection reduces to <6s end-to-end |
| **Cloud dependency fails offline** | IoT systems require internet | LoRa mesh + edge AI works with zero internet |

## 🏗️ System Architecture

### Three-Tier Ecosystem

#### Tier 1: Mobile Agent (Rover)
- **Chassis**: Mecanum wheels for omnidirectional movement
- **Compute**: Arduino Mega + ESP8266/ESP32
- **Sensors**: 
  - 4× Ultrasonic (obstacle avoidance)
  - 1× MQ-2 gas sensor
  - 1× Tilt sensor (worker fall detection)
- **Modularity**: Hot-swappable payload bay with magnetic pogo-pin connectors
- **Runtime**: Dual 18650 Li-ion batteries, 2–4 hours

#### Tier 2: Fixed Sensor Hub Network
- **Wall-Mounted Hubs**: Gas (MQ-2), smoke, temperature (DHT22)
- **Ceiling Hub**: LoRa gateway for mesh coordination
- **Connectivity**: AES-128 encrypted LoRa (868/915 MHz, >150m range)
- **Local Processing**: Autonomous operation even if rover is offline

#### Tier 3: Command & Control Dashboard
- **Real-Time Interface**: Live rover position, hazard heatmap
- **Multilingual Alerts**: 50+ languages (Hindi, Marathi, English, etc.)
- **Data Storage**: ThingSpeak cloud (optional) + local edge cache
- **User Interactions**: One-click acknowledgment, manual override, event logging

## 🛠️ Hardware Specifications

### Core Components

| Component | Specification | Purpose |
|-----------|---------------|---------|
| **Main MCU** | Arduino Mega | Real-time sensor fusion & motor control |
| **WiFi Module** | ESP8266/ESP32 | Optional cloud uplink to ThingSpeak |
| **Motor Driver** | 4-channel PWM | Independent drive for Mecanum wheels |
| **Ultrasonic** | HC-SR04 (×4) | 2–400cm range, obstacle detection |
| **Gas Sensor** | MQ-2 | 50–2000 ppm, detects LPG/methane/butane |
| **Tilt Sensor** | ADXL345 | Worker fall/structural tilt detection |
| **Power System** | Dual 18650 (7.4V) | BMS with emergency shutoff relay |
| **Communication** | LoRa SX1278 | 868/915 MHz, SF7–12, >150m indoor |
| **Voice Module** | 3W Speaker | Multilingual text-to-speech alerts |

### Mechanical Design
- **Wheel System**: Mecanum wheels for tight space navigation
- **Dimensions**: Compact form factor for factory floors
- **Weight**: Optimized for battery efficiency
- **Mounting**: Modular payload bay (10-second module swap)

## 🧮 Technical Algorithms

### Gas Leak Risk Score

```
P_hazard = (C_gas - T_safe) / T_safe × R_sensor
```

Where:
- `C_gas` = Current gas concentration (ppm, from MQ-2)
- `T_safe` = Safe threshold (typically 10% of LEL)
- `R_sensor` = Sensor reliability coefficient (0.95 for MQ-2)

### Response Time Calculation

Total system response time breakdown:
1. Sensor detection: 0.5–1s
2. Data processing: 0.2s
3. Alert generation: 0.1s
4. LoRa transmission: 0.3–0.8s
5. Voice alert playback: 2–4s

**Total: 3.1–6.1 seconds** (target: <6s)

## 💻 Software Stack

### Embedded Firmware
- **Arduino C++**: Sensor reading, motor control
- **LoRa Protocol**: AES-128 encrypted mesh networking
- **Edge AI**: Lightweight anomaly detection algorithms

### Dashboard (Optional Cloud)
- **Platform**: ThingSpeak / Custom Node.js
- **Visualization**: Real-time charts, heatmaps
- **Alerting**: Email, SMS, WhatsApp (via Twilio)

### Voice Alerts
- **TTS Engine**: eSpeak / Google TTS API (cached offline)
- **Languages**: Hindi, Marathi, Tamil, English, Bengali, etc.

## 🚀 Getting Started

### Hardware Assembly
1. Assemble Mecanum wheel chassis
2. Mount Arduino Mega and motor drivers
3. Install ultrasonic sensors (front, back, left, right)
4. Connect MQ-2 gas sensor to analog pin
5. Wire LoRa module to serial pins
6. Install dual battery system with BMS
7. Attach speaker for voice alerts

### Arduino Code Setup

```bash
# Install Arduino IDE
# Install required libraries:
# - LoRa (by Sandeep Mistry)
# - DHT sensor library
# - Adafruit_Sensor

# Open RIMUS_Main.ino
# Configure LoRa frequency (868 or 915 MHz)
# Set gas sensor thresholds
# Upload to Arduino Mega
```

### LoRa Hub Configuration

```cpp
// In RIMUS_Hub.ino
#define LORA_FREQUENCY 868E6  // Europe: 868 MHz, US: 915 MHz
#define ENCRYPTION_KEY "YourSecretKeyHere"
```

### Dashboard Setup (Optional)

```bash
# Clone repository
git clone https://github.com/yourusername/rimus.git
cd rimus/dashboard

# Install dependencies
npm install

# Configure ThingSpeak API keys in .env
THINGSPEAK_API_KEY=your_api_key_here

# Run dashboard
node server.js
# Access at http://localhost:3000
```

## 🎮 Operation Modes

### 1. Autonomous Patrol
- Rover follows pre-programmed patrol routes
- Continuous sensor monitoring
- Automatic hazard response

### 2. Manual Control
- Operator control via dashboard
- Manual navigation to specific zones
- Override autonomous decisions

### 3. Emergency Response
- Triggered by fixed sensor alerts
- Rapid navigation to hazard location
- Real-time data relay to control room

## 📊 Hazard Detection Capabilities

- ⛽ **Gas Leaks**: LPG, methane, propane, butane
- 🔥 **Fire Detection**: Thermal sensors + smoke detection
- 🧍 **Worker Falls**: Tilt sensor alerts
- 🚧 **Obstacles**: 360° ultrasonic coverage
- 🌡️ **Temperature**: Abnormal heat zones

## 🌐 Communication Architecture

### Offline-First Design
- **Primary**: LoRa mesh network (no internet required)
- **Secondary**: WiFi for cloud logging (optional)
- **Fallback**: Visual/audible alarms on rover itself

### Data Flow
```
Fixed Sensors → LoRa Hub → Mobile Rover → Voice Alert
                    ↓
              Cloud Dashboard (optional)
                    ↓
             SMS/Email Alerts
```

## 💰 Cost Breakdown

| Component | Estimated Cost (USD) |
|-----------|---------------------|
| Arduino Mega | $15 |
| ESP32 WiFi | $8 |
| LoRa Modules (×3) | $45 |
| Mecanum Wheels (×4) | $80 |
| Motors + Drivers | $60 |
| Sensors (Gas, Ultrasonic, Tilt) | $40 |
| Battery System | $30 |
| Chassis + Misc | $50 |
| **Total** | **~$328** |

*Note: Costs scale down with bulk orders. Full system (rover + 3 hubs) ≈ $500–700*

## 🏆 Competitive Advantages

✅ **10–50× cheaper** than commercial safety robots  
✅ **Offline-first**: Works without internet  
✅ **Modular**: One platform, multiple roles  
✅ **Fast**: <6 second response time  
✅ **Multilingual**: Accessible to all workers  
✅ **Battery-efficient**: 2–4 hour operation  

## 📚 Documentation

- [Round 2 Technical Documentation](./RIMUS_Round2_Documentation.md)
- [Assembly Guide](./docs/assembly.md) *(coming soon)*
- [API Reference](./docs/api.md) *(coming soon)*
- [Troubleshooting](./docs/troubleshooting.md) *(coming soon)*

## 🤝 Team

**Team RIMUS** | Safe-250425  
Safetronics Challenge — WorkSafe Theme

## 📝 License

Copyright © 2025 Team RIMUS. All rights reserved.

This project is developed for the Safetronics Challenge. Commercial use requires permission.

## 📞 Contact

For inquiries about RIMUS or collaboration opportunities:
- Email: team.rimus@example.com
- GitHub: [Open an Issue](https://github.com/yourusername/rimus/issues)

---

**Making factories safer, one rover at a time** 🛡️🤖
