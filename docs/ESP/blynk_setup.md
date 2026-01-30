# Blynk IoT Platform Setup Guide

This guide explains how to integrate the Smart Fan Speed Controller (ESP8266 version) with the Blynk IoT platform for remote monitoring and control.

## Prerequisites

1. **Blynk Account**: Create a free account at [blynk.io](https://blynk.io)
2. **Blynk App**: Download the Blynk app from App Store or Google Play
3. **Blynk Library**: Install Blynk library in Arduino IDE

## Step 1: Install Blynk Library

1. Open Arduino IDE
2. Go to `Sketch > Include Library > Manage Libraries`
3. Search for "Blynk"
4. Install **Blynk ESP8266** library

Alternatively, install via command line:
```bash
cd ~/Documents/Arduino/libraries
git clone https://github.com/blynkkk/blynk-library.git Blynk
```

## Step 2: Create Blynk Project

### Using Blynk Web Dashboard

1. Log in to [blynk.cloud](https://blynk.cloud)
2. Click **"Create New Template"**
3. Fill in the details:
   - **Name**: Smart Fan Controller
   - **Hardware**: ESP8266
   - **Connection Type**: WiFi
4. Note down the following credentials:
   - **Template ID**
   - **Device Name**

### Using Blynk Mobile App

1. Open Blynk app
2. Tap **"+ New Device"**
3. Choose **"From Template"**
4. Create a new template:
   - **Name**: Smart Fan
   - **Hardware**: ESP8266
5. Add the following datastreams:
   - Temperature (Virtual Pin V0, Type: Double)
   - Fan Speed (Virtual Pin V1, Type: Integer)
   - Mode (Virtual Pin V2, Type: Integer)
6. Create the device and note the **Auth Token**

## Step 3: Update ESP8266 Code

Edit the ESP8266 source file and update the Blynk configuration:

```cpp
// Blynk Configuration
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_DEVICE_NAME "SmartFan"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
#define BLYNK_PRINT Serial
```

### Add Blynk Libraries

Add these includes at the top of the file:

```cpp
#include <BlynkSimpleEsp8266.h>
```

### Add Blynk Initialization

In the `setup()` function, add Blynk initialization:

```cpp
// Initialize Blynk
Blynk.config(BLYNK_AUTH_TOKEN);
Blynk.connect();
```

### Add Blynk Sync Handler

Add this function to sync Blynk when connected:

```cpp
BLYNK_CONNECTED() {
    Blynk.syncVirtual(V0, V1, V2);
}
```

### Add Blynk Write Handlers

Add these handlers for remote control:

```cpp
// Handle fan speed slider from Blynk
BLYNK_WRITE(V1) {
    int speed = param.asInt();
    manualSpeed = speed;
    manualMode = 1;  // Switch to manual mode
    Blynk.virtualWrite(V2, manualMode);
}

// Handle mode toggle from Blynk
BLYNK_WRITE(V2) {
    manualMode = param.asInt();
}

// Send temperature to Blynk
void sendTempToBlynk() {
    Blynk.virtualWrite(V0, currentTemperature);
}

// Send fan speed to Blynk
void sendSpeedToBlynk() {
    Blynk.virtualWrite(V1, map(fanSpeed, 0, 1023, 0, 100));
}
```

Call these functions in the main loop:

```cpp
// In the main loop, add:
Blynk.run();
sendTempToBlynk();
sendSpeedToBlynk();
```

## Step 4: Create Blynk Mobile Dashboard

### Add Widgets

1. **Temperature Display**
   - Widget: Labeled Value
   - Datastream: V0 (Temperature)
   - Label: "Temperature: %f°C"

2. **Fan Speed Control**
   - Widget: Slider
   - Datastream: V1 (Fan Speed)
   - Range: 0-100
   - Label: "Fan Speed"

3. **Mode Switch**
   - Widget: Switch
   - Datastream: V2 (Mode)
   - Labels: "Auto", "Manual"

4. **Status Indicator**
   - Widget: LED
   - Datastream: V2
   - Color: Green (Auto), Orange (Manual)

## Step 5: Test the Integration

1. **Upload Code**: Upload the modified code to ESP8266
2. **Open Serial Monitor**: Check connection status (115200 baud)
3. **Open Blynk App**: Should see live temperature readings
4. **Test Controls**: Try adjusting fan speed from the app
5. **Verify Sync**: Changes should reflect on both web and device

## Complete Blynk Code Example

Here's a complete example of how to integrate Blynk:

```cpp
/**
 * Smart Fan Speed Controller - ESP8266 with Blynk
 * Complete Blynk Integration Example
 */

// ============== INCLUDE LIBRARIES ==============
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <BlynkSimpleEsp8266.h>

// ============== CONFIGURATION ==============
// WiFi Configuration
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";

// Blynk Configuration
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_DEVICE_NAME "SmartFan"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
#define BLYNK_PRINT Serial

// ============== GLOBAL VARIABLES ==============
float currentTemperature = 0.0;
int fanSpeed = 0;
int manualMode = 0;
int manualSpeed = 50;

// ============== SETUP FUNCTION ==============
void setup() {
    Serial.begin(115200);
    
    // Connect to WiFi
    WiFi.begin(wifi_ssid, wifi_password);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi Connected!");
    
    // Initialize Blynk
    Blynk.config(BLYNK_AUTH_TOKEN);
    Blynk.connect();
    
    // Rest of setup code...
}

// ============== MAIN LOOP ==============
void loop() {
    Blynk.run();
    // Rest of loop code...
}

// ============== BLYNK HANDLERS ==============
BLYNK_CONNECTED() {
    Serial.println("Blynk Connected!");
    Blynk.syncVirtual(V0, V1, V2);
}

BLYNK_WRITE(V1) {
    manualSpeed = param.asInt();
    manualMode = 1;
    Blynk.virtualWrite(V2, manualMode);
}

BLYNK_WRITE(V2) {
    manualMode = param.asInt();
}

void sendBlynkUpdates() {
    Blynk.virtualWrite(V0, currentTemperature);
    Blynk.virtualWrite(V1, map(fanSpeed, 0, 1023, 0, 100));
    Blynk.virtualWrite(V2, manualMode);
}
```

## Troubleshooting Blynk Connection

| Problem | Possible Cause | Solution |
|---------|----------------|----------|
| Blynk not connecting | Wrong Auth Token | Double-check Template ID and Auth Token |
| No data display | Incorrect Virtual Pins | Verify datastream virtual pins |
| Widget not working | Datastream type mismatch | Match widget type to datastream type |
| Offline device | WiFi disconnection | Check WiFi signal strength |

## Blynk Limits (Free Account)

| Feature | Limit |
|---------|-------|
| Energy Points | 2,000 |
| Devices | 2 |
| Datastreams | 10 |
| Emails/day | 1 |
| SMS/day | 1 |

## Advanced Blynk Features

### Notifications
```cpp
if (currentTemperature > 40.0) {
    Blynk.notify("Warning: Temperature too high!");
}
```

### Email Alerts
```cpp
if (currentTemperature > 45.0) {
    Blynk.email("Alert", "Temperature exceeded 45°C!");
}
```

### Super Charts
Create historical charts for:
- Temperature over time
- Fan speed changes
- Daily/weekly patterns

## Security Notes

1. **Auth Token**: Keep your Auth Token private
2. **Template ID**: Don't share in public repositories
3. **WiFi Credentials**: Use environment variables or configuration files
4. **HTTPS**: Enable HTTPS for production use

## Additional Resources

- [Blynk Documentation](https://docs.blynk.io/)
- [Blynk Community](https://community.blynk.cc/)
- [Blynk Examples](https://examples.blynk.cc/)

---

**Created by Francis Masanja (masanjafrancis5-at-gmail.com)**

