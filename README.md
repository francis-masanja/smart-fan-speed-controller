# Smart Fan Speed Controller

**An energy-saving device for hot climates. This controller automatically adjusts your fan's speed based on room temperature, keeping you comfortable while reducing electricity consumption.**

---

## 📋 Table of Contents

- [About](#about)
- [Features](#features)
- [Tech Stack](#tech-stack)
- [Hardware Requirements](#hardware-requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Wiring Diagrams](#wiring-diagrams)
- [Configuration](#configuration)
- [Project Structure](#project-structure)
- [Author](#author)
- [License](#license)

---

## About

The Smart Fan Speed Controller is an IoT-enabled device that automatically adjusts fan speed based on ambient temperature. It's designed for energy efficiency and comfort in hot climates.

- **Arduino Version**: Basic standalone temperature-based control
- **ESP8266 Version**: WiFi-enabled with web interface for remote control

---

## Features

### Automatic Mode
- 🎯 **Automatic speed adjustment** based on temperature readings
- 🌡️ **Temperature-based control** with configurable thresholds
- ⚡ **Energy saving** by optimizing fan speed
- 🔧 **Configurable thresholds** for personalized comfort

### ESP8266 Version (Additional Features)
- 📶 **WiFi connectivity** for remote monitoring
- 🌐 **Web-based control interface**
- 🔄 **OTA (Over-The-Air) updates**
- ☁️ **Blynk IoT platform integration** (optional)
- 📱 **Mobile-friendly web interface**

---

## Tech Stack

| Component | Technology |
|-----------|------------|
| Microcontroller | Arduino UNO / ESP8266 (NodeMCU) |
| Temperature Sensor | LM35 (Analog) |
| Fan Control | TRIAC + Optocoupler (MOC3021) |
| Connectivity | WiFi (ESP8266 only) |
| Platform | Arduino IDE |
| Cloud Service | Blynk IoT (optional) |

---

## Hardware Requirements

### Common Components
- **LM35 Temperature Sensor** - 1 piece
- **TRIAC (BT136 or similar)** - 1 piece
- **Optocoupler (MOC3021)** - 1 piece
- **10kΩ Resistor** - 1 piece
- **330Ω Resistor** - 1 piece
- **1kΩ Resistor** - 1 piece
- **AC Fan** (or motor) - 1 piece
- **Breadboard/PCB** - 1 piece
- **Jumper wires** - as needed

### For Arduino Version
- **Arduino UNO** - 1 piece

### For ESP8266 Version
- **ESP8266 (NodeMCU)** - 1 piece
- **Micro USB cable** - 1 piece

---

## Installation

### Arduino IDE Setup

1. **Download and install Arduino IDE**
   - [Windows](https://www.arduino.cc/en/Guide/Windows)
   - [macOS](https://www.arduino.cc/en/Guide/MacOSX)
   - [Linux](https://www.arduino.cc/en/Guide/Linux)

2. **For ESP8266 only - Add ESP8266 Board Support**
   - Open Arduino IDE
   - Go to `File > Preferences`
   - Add this URL to "Additional Boards Manager URLs":
     ```
     http://arduino.esp8266.com/stable/package_esp8266com_index.json
     ```
   - Go to `Tools > Board > Boards Manager`
   - Search for "ESP8266" and install

3. **Open the project file**
   - Arduino: `src/Arduino/smart_fan_speed_controller.ino`
   - ESP8266: `src/ESP/smart_fan_speed_controller.ino`

4. **Select your board**
   - Arduino: `Tools > Board > Arduino UNO`
   - ESP8266: `Tools > Board > NodeMCU 1.0 (ESP-12E Module)`

5. **Upload the code**
   - Connect your board via USB
   - Select the correct port
   - Click the Upload button

---

## Usage

### Arduino Version

1. **Power on** the Arduino UNO
2. **Connect the fan** to the TRIAC circuit
3. **The fan will automatically adjust** speed based on temperature
4. **Monitor via Serial Monitor** (Tools > Serial Monitor, 9600 baud)

### ESP8266 Version

1. **Configure WiFi credentials** in the code
2. **Upload the code** to ESP8266
3. **Find the IP address** in Serial Monitor
4. **Open web browser** and navigate to the IP address
5. **Control via web interface** - Toggle between Auto/Manual mode and adjust speed

---

## Wiring Diagrams

### Arduino Wiring
```
LM35 Sensor:
  VCC  → 5V
  GND  → GND
  OUT  → A0

TRIAC Control:
  MOC3021 Pin 1  → Arduino Pin 3 (through 330Ω resistor)
  MOC3021 Pin 2  → GND
  MOC3021 Pin 4  → GND
  MOC3021 Pin 6  → BT136 Gate (through 1kΩ resistor)
  
BT136:
  T1  → AC Load
  T2  → AC Load
  G   → MOC3021 Pin 6 (through 1kΩ resistor)
```

### ESP8266 Wiring
```
LM35 Sensor:
  VCC  → 3V3
  GND  → GND
  OUT  → A0

TRIAC Control:
  MOC3021 Pin 1  → ESP8266 D1 (GPIO5) (through 330Ω resistor)
  MOC3021 Pin 2  → GND
  MOC3021 Pin 4  → GND
  MOC3021 Pin 6  → BT136 Gate (through 1kΩ resistor)
  
BT136:
  T1  → AC Load
  T2  → AC Load
  G   → MOC3021 Pin 6 (through 1kΩ resistor)
```

**Note**: Detailed wiring diagrams with schematics are available in the `docs/` directory.

---

## Configuration

### Temperature Thresholds

You can modify these values in the code:

```cpp
#define TEMP_MIN 20.0    // Minimum temperature for fan to turn on
#define TEMP_MAX 40.0    // Temperature at which fan runs at full speed
#define FAN_SPEED_MIN 50 // Minimum fan speed (0-255 for Arduino, 0-1023 for ESP8266)
#define FAN_SPEED_MAX 255// Maximum fan speed
```

### WiFi Configuration (ESP8266 Only)

```cpp
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";
```

---

## Project Structure

```
smart-fan-speed-controller/
├── LICENSE
├── README.md
├── TODO.md
├── src/
│   ├── Arduino/
│   │   └── smart_fan_speed_controller.ino
│   └── ESP/
│       └── smart_fan_speed_controller.ino
└── docs/
    ├── Arduino/
    │   └── wiring_diagram.md
    └── ESP/
        ├── wiring_diagram.md
        └── blynk_setup.md
```

---

## Author

**Francis Masanja**

- Email: masanjafrancis5-at-gmail.com
- GitHub: [Your GitHub Profile]

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

---

## Support

For support, email masanjafrancis5-at-gmail.com or open an issue in the repository.

---

**Made with ❤️ by Francis Masanja**

*"Keeping you cool, one degree at a time."*

