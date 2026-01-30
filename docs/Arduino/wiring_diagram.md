# Arduino Wiring Diagram

This document provides detailed wiring instructions for the Smart Fan Speed Controller using Arduino UNO.

## Components Required

| Quantity | Component | Description |
|----------|-----------|-------------|
| 1 | Arduino UNO | Main microcontroller |
| 1 | LM35 | Temperature sensor |
| 1 | MOC3021 | Optocoupler (for TRIAC isolation) |
| 1 | BT136 | TRIAC (for AC fan control) |
| 1 | 10kΩ Resistor | LM35 pull-down (optional) |
| 1 | 330Ω Resistor | MOC3021 current limiting |
| 1 | 1kΩ Resistor | TRIAC gate resistor |
| 1 | AC Fan/Motor | 120V or 230V AC fan |
| 1 | Breadboard | For prototyping |
| - | Jumper wires | For connections |

## Circuit Diagram

### LM35 Temperature Sensor

```
        +5V
         |
         |
        [ ]
        | |  LM35
        | |
        [ ]
         |
         |--------> A0 (Arduino Analog Pin)
         |
        GND
```

**Pin Configuration:**
- **VCC (Pin 1)** → Arduino 5V
- **GND (Pin 2)** → Arduino GND
- **VOUT (Pin 3)** → Arduino A0

### TRIAC Control Circuit

```
Arduino Pin 3 (PWM)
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

### Complete Wiring Connections

#### LM35 Sensor Connections
```
LM35 Pin 1 (VCC)  → Arduino 5V
LM35 Pin 2 (GND)  → Arduino GND
LM35 Pin 3 (VOUT) → Arduino A0
```

#### MOC3021 Optocoupler Connections
```
MOC3021 Pin 1 (Anode) → Arduino Pin 3 (through 330Ω resistor)
MOC3021 Pin 2 (Cathode) → Arduino GND
MOC3021 Pin 4 (NC) → Arduino GND
MOC3021 Pin 6 (Triac Out) → BT136 Gate (through 1kΩ resistor)
```

#### BT136 TRIAC Connections
```
BT136 Pin 1 (T1)   → AC Load (Fan) Live wire
BT136 Pin 2 (T2)   → AC Neutral
BT136 Pin 3 (Gate) → MOC3021 Pin 6 (through 1kΩ resistor)
```

## Safety Warnings

⚠️ **IMPORTANT SAFETY NOTES:**

1. **High Voltage**: This circuit involves mains voltage (120V or 230V AC). Always disconnect power before working on the circuit.

2. **Isolation**: The optocoupler (MOC3021) provides optical isolation between the low-voltage Arduino circuit and the high-voltage AC circuit.

3. **Heat Dissipation**: The TRIAC may require a heat sink depending on the fan load.

4. **Proper Enclosure**: Always mount the finished project in a proper enclosure.

5. **Grounding**: Ensure proper grounding for safety.

## Pin Summary

| Arduino Pin | Function | Connected To |
|-------------|----------|--------------|
| A0 | Temperature Sensor Input | LM35 VOUT |
| Pin 3 | TRIAC Control (PWM) | MOC3021 Anode |
| 5V | Power | LM35 VCC |
| GND | Ground | LM35 GND, MOC3021, TRIAC |

## Testing

1. **Voltage Test**: Verify 5V and GND connections
2. **Sensor Test**: Upload a simple test sketch to read LM35 values
3. **Control Test**: Test PWM output on Pin 3
4. **Full Test**: Connect AC load and test automatic control

## Troubleshooting

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| No temperature reading | LM35 wiring incorrect | Check VCC, GND, VOUT connections |
| Fan not responding | TRIAC not triggering | Check MOC3021 and BT136 connections |
| Unstable readings | Noise/Interference | Add capacitor (0.1µF) across LM35 VCC-GND |
| Fan always on | TRIAC stuck | Check for proper grounding |

## Images

*Schematic diagrams and photos will be added here.*

