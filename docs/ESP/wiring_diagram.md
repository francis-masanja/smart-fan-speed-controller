# ESP8266 Wiring Diagram

This document provides detailed wiring instructions for the Smart Fan Speed Controller using ESP8266 (NodeMCU).

## Components Required

| Quantity | Component | Description |
|----------|-----------|-------------|
| 1 | NodeMCU ESP8266 | WiFi-enabled microcontroller |
| 1 | LM35 | Temperature sensor |
| 1 | MOC3021 | Optocoupler (for TRIAC isolation) |
| 1 | BT136 | TRIAC (for AC fan control) |
| 1 | 10kΩ Resistor | LM35 pull-down (optional) |
| 1 | 330Ω Resistor | MOC3021 current limiting |
| 1 | 1kΩ Resistor | TRIAC gate resistor |
| 1 | AC Fan/Motor | 120V or 230V AC fan |
| 1 | Breadboard/PCB | For prototyping |
| - | Jumper wires | For connections |
| 1 | Micro USB Cable | For power and programming |

## Circuit Diagram

### LM35 Temperature Sensor

```
        +3.3V
         |
         |
        [ ]
        | |  LM35
        | |
        [ ]
         |
         |--------> A0 (ESP8266 Analog Pin)
         |
        GND
```

**Pin Configuration:**
- **VCC (Pin 1)** → ESP8266 3V3
- **GND (Pin 2)** → ESP8266 GND
- **VOUT (Pin 3)** → ESP8266 A0 (ADC)

### TRIAC Control Circuit

```
ESP8266 D1 (GPIO5, PWM)
      |
     [330Ω]
      |
      +-----> MOC3021 Pin 1
      |
      |
   MOC3021 Optocoupler
      |
      +-----> MOC3021 Pin 2 → GND
      |
      +-----> MOC3021 Pin 4 → GND
      |
     [1kΩ]
      |
      +-----> BT136 Gate (Pin 3)
      |
     GND
      
      BT136 TRIAC
      |
 T1 --+----> AC Load (Fan)
      |
      |
 T2 --+----> AC Neutral
      |
      |
 G ---+----> From MOC3021 Pin 6
```

### ESP8266 Pinout (NodeMCU)

```
        ┌─────────────────────────────┐
        │                             │
   GND ─┤ ○                          │
    3V ─┤ ○                          │
   EN  ─┤ ○                          │
  GPIO16 ─┤ ○   (D0)                  │
  GPIO5  ─┤ ○   (D1) ← TRIAC Control  │
  GPIO4  ─┤ ○   (D2)                  │
  GPIO0  ─┤ ○   (D3)                  │
  GPIO2  ─┤ ○   (D4)    LED_BUILTIN   │
   GND  ─┤ ○                          │
  GPIO14 ─┤ ○   (D5)                  │
  GPIO12 ─┤ ○   (D6)                  │
  GPIO13 ─┤ ○   (D7)                  │
   GND  ─┤ ○                          │
  GPIO15 ─┤ ○   (D8)                  │
  GPIO3  ─┤ ○   (RX)                  │
  GPIO1  ─┤ ○   (TX)                  │
        │                             │
        │    ○ ○ ○ ○ ○ ○ ○ ○ ○       │
        │    A0 GND D0 D1 D2 D3 D4 3V │
        └─────────────────────────────┘
```

### Complete Wiring Connections

#### LM35 Sensor Connections
```
LM35 Pin 1 (VCC)  → ESP8266 3V3
LM35 Pin 2 (GND)  → ESP8266 GND
LM35 Pin 3 (VOUT) → ESP8266 A0
```

#### MOC3021 Optocoupler Connections
```
MOC3021 Pin 1 (Anode) → ESP8266 D1 (through 330Ω resistor)
MOC3021 Pin 2 (Cathode) → ESP8266 GND
MOC3021 Pin 4 (NC) → ESP8266 GND
MOC3021 Pin 6 (Triac Out) → BT136 Gate (through 1kΩ resistor)
```

#### BT136 TRIAC Connections
```
BT136 Pin 1 (T1)   → AC Load (Fan) Live wire
BT136 Pin 2 (T2)   → AC Neutral
BT136 Pin 3 (Gate) → MOC3021 Pin 6 (through 1kΩ resistor)
```

## Power Supply

### Option 1: USB Power (Recommended for Testing)
```
NodeMCU ← Micro USB ← Computer/USB Charger (5V)
```

### Option 2: External Power (for Production)
```
    +5V
     |
  [7805]  (5V Regulator)
     |
     +─────> ESP8266 Vin
     |
    GND
```

**Note**: ESP8266 requires stable 3.3V logic. Use a voltage regulator if providing 5V.

## Pin Summary

| ESP8266 Pin | Function | Connected To |
|-------------|----------|--------------|
| A0 | Temperature Sensor Input | LM35 VOUT |
| D1 (GPIO5) | TRIAC Control (PWM) | MOC3021 Anode |
| 3V3 | Power | LM35 VCC |
| GND | Ground | LM35 GND, MOC3021, TRIAC |

## WiFi Configuration

The ESP8266 will connect to your WiFi network. The default configuration in the code:

```cpp
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";
```

After uploading, check the Serial Monitor (115200 baud) to see the assigned IP address.

## Safety Warnings

⚠️ **IMPORTANT SAFETY NOTES:**

1. **High Voltage**: This circuit involves mains voltage (120V or 230V AC). Always disconnect power before working on the circuit.

2. **Isolation**: The optocoupler (MOC3021) provides optical isolation between the low-voltage ESP8266 circuit and the high-voltage AC circuit.

3. **Current Requirements**: ESP8266 can provide limited current on 3.3V rail. For stable operation, use external 3.3V regulator.

4. **Heat Dissipation**: The TRIAC may require a heat sink depending on the fan load.

5. **Proper Enclosure**: Always mount the finished project in a proper enclosure.

6. **WiFi Range**: Ensure ESP8266 is within range of your WiFi router.

## Testing

1. **Board Test**: Verify ESP8266 boots and connects to WiFi
2. **Sensor Test**: Check temperature readings via web interface
3. **Control Test**: Test PWM output on D1
4. **Web Interface Test**: Access web page and toggle controls
5. **Full Test**: Connect AC load and test automatic control

## Troubleshooting

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| ESP8266 not connecting to WiFi | Incorrect credentials | Check SSID and password in code |
| No temperature reading | LM35 wiring incorrect | Check 3.3V, GND, A0 connections |
| Fan not responding | TRIAC not triggering | Check MOC3021 and BT136 connections |
| Web page not loading | Wrong IP address | Check Serial Monitor for correct IP |
| Intermittent readings | Power supply issues | Use stable 3.3V power supply |

## Accessing the Web Interface

1. **Find IP Address**: Open Serial Monitor (115200 baud) after upload
2. **Open Browser**: Navigate to http://YOUR_ESP_IP_ADDRESS
3. **Controls**:
   - Toggle between Auto/Manual mode
   - Adjust fan speed in manual mode
   - View current temperature and fan speed

## OTA Updates

The ESP8266 supports Over-The-Air (OTA) updates:
1. Navigate to `http://YOUR_ESP_IP_ADDRESS/update`
2. Enter username: `admin`
3. Enter password: `password`
4. Upload new .bin file

**Note**: Change default credentials for security!

