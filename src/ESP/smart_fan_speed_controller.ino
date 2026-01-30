/**
 * Smart Fan Speed Controller - ESP8266 Source Code
 * 
 * IoT-based Smart Fan Speed Controller with Web Interface
 * Created: Francis Masanja
 * Email: masanjafrancis5-at-gmail.com
 * Version: 1.0.0
 * 
 * Hardware: ESP8266 (NodeMCU), LM35 Temperature Sensor, TRIAC, Optocoupler
 * Platform: Arduino IDE with ESP8266 Core
 * Cloud Service: Blynk IoT Platform (optional)
 * WiFi: 2.4GHz network
 */

// ============== INCLUDE LIBRARIES ==============
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPUpdateServer.h>
#include <WiFiClient.h>

// ============== CONFIGURATION ==============

// WiFi Configuration
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";

// Static IP Configuration (optional - comment out for DHCP)
IPAddress staticIP(192, 168, 1, 100);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress dns(8, 8, 8, 8);

// Web Server Configuration
ESP8266WebServer server(80);
ESP8266HTTPUpdateServer httpUpdater;

// OTA Update Credentials
const char* ota_username = "admin";
const char* ota_password = "password";

// Temperature Sensor Configuration (LM35)
#define TEMP_SENSOR_PIN A0        // ESP8266 analog input
#define ADC_MAX_VALUE 1023.0      // 10-bit ADC maximum value
#define VREF 3.3                  // ESP8266 reference voltage
#define TEMP_CALIBRATION 0.0      // Temperature calibration offset

// Fan Control Configuration (TRIAC Control)
#define TRIAC_GATE_PIN D1         // TRIAC gate connected to D1 (GPIO5)
#define PWM_FREQUENCY 1000        // PWM frequency in Hz

// Temperature Thresholds (in Celsius)
#define TEMP_MIN 22.0             // Minimum temperature for fan to turn on
#define TEMP_MAX 38.0             // Temperature at which fan runs at full speed
#define FAN_SPEED_MIN 80          // Minimum fan speed (0-1023 for ESP8266)
#define FAN_SPEED_MAX 1023        // Maximum fan speed (0-1023 for ESP8266)

// Blynk Configuration (optional - comment out if not using Blynk)
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_DEVICE_NAME "SmartFan"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
#define BLYNK_PRINT Serial

// Timing Configuration
#define TEMP_READ_INTERVAL 2000   // Read temperature every 2 seconds
#define SERIAL_BAUD 115200        // Serial monitor baud rate

// ============== GLOBAL VARIABLES ==============
float currentTemperature = 0.0;
float previousTemperature = 0.0;
int fanSpeed = 0;
int manualMode = 0;               // 0 = automatic, 1 = manual
int manualSpeed = 512;            // Manual fan speed (0-1023)
unsigned long lastTempReadTime = 0;

// Web page HTML
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>Smart Fan Speed Controller</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta http-equiv="Content-Type" content="text/html; charset=utf-8">
  <style>
    html {font-family: Arial; display: inline-block; text-align: center;}
    body {background-color: #f4f4f4; margin: 0; padding: 20px;}
    .container {max-width: 500px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.1);}
    h1 {color: #444; margin-bottom: 20px;}
    .card {background: #fff; padding: 15px; margin: 10px 0; border-radius: 5px; box-shadow: 0 2px 5px rgba(0,0,0,0.1);}
    .temp {font-size: 48px; font-weight: bold; color: #ff6b35;}
    .speed {font-size: 36px; font-weight: bold; color: #4CAF50;}
    .switch {position: relative; display: inline-block; width: 60px; height: 34px;}
    .switch input {opacity: 0; width: 0; height: 0;}
    .slider {position: absolute; cursor: pointer; top: 0; left: 0; right: 0; bottom: 0; background-color: #ccc; transition: .4s; border-radius: 34px;}
    .slider:before {position: absolute; content: ""; height: 26px; width: 26px; left: 4px; bottom: 4px; background-color: white; transition: .4s; border-radius: 50%;}
    input:checked + .slider {background-color: #2196F3;}
    input:checked + .slider:before {transform: translateX(26px);}
    .slider-range {width: 100%; height: 15px; border-radius: 5px; background: #d3d3d3; outline: none; opacity: 0.7; transition: .2s;}
    .status {font-size: 14px; color: #666;}
    .author {margin-top: 20px; font-size: 12px; color: #999;}
  </style>
</head>
<body>
  <div class="container">
    <h1>Smart Fan Controller</h1>
    <div class="card">
      <p class="status">Temperature</p>
      <p class="temp">%TEMP%°C</p>
    </div>
    <div class="card">
      <p class="status">Fan Speed</p>
      <p class="speed">%SPEED%%</p>
    </div>
    <div class="card">
      <p>Mode: %MODE%</p>
      <label class="switch">
        <input type="checkbox" onchange="toggleMode(this)" %MANUAL_CHECKED%>
        <span class="slider"></span>
      </label>
      <p class="status">Auto / Manual</p>
    </div>
    <div class="card">
      <p class="status">Manual Speed Control</p>
      <input type="range" min="0" max="100" value="%MANUAL_SPEED%" class="slider-range" onchange="updateSpeed(this.value)">
      <p id="speedValue" class="status">%MANUAL_SPEED%%%</p>
    </div>
    <p class="status">Last Update: %TIME%</p>
    <p class="author">Created by Francis Masanja (masanjafrancis5-at-gmail.com)</p>
  </div>
  <script>
    function toggleMode(checkbox) {
      var xhr = new XMLHttpRequest();
      xhr.open('GET', '/toggleMode', true);
      xhr.send();
    }
    function updateSpeed(value) {
      var xhr = new XMLHttpRequest();
      xhr.open('GET', '/setSpeed?s=' + value, true);
      xhr.send();
      document.getElementById('speedValue').innerHTML = value + '%';
    }
    setInterval(function() {
      var xhr = new XMLHttpRequest();
      xhr.open('GET', '/status', true);
      xhr.onreadystatechange = function() {
        if(this.readyState == 4 && this.status == 200) {
          var data = this.responseText.split(',');
          document.querySelector('.temp').innerHTML = data[0] + '°C';
          document.querySelector('.speed').innerHTML = data[1] + '%';
        }
      };
      xhr.send();
    }, 5000);
  </script>
</body>
</html>
)rawliteral";

// ============== SETUP FUNCTION ==============
void setup() {
    // Start serial communication
    Serial.begin(SERIAL_BAUD);
    Serial.println(F("==================================="));
    Serial.println(F("   Smart Fan Speed Controller"));
    Serial.println(F("   by Francis Masanja"));
    Serial.println(F("   ESP8266 Version 1.0.0"));
    Serial.println(F("==================================="));
    
    // Configure TRIAC control pin
    pinMode(TRIAC_GATE_PIN, OUTPUT);
    analogWrite(TRIAC_GATE_PIN, 0);  // Start with fan off
    
    // Set PWM frequency
    analogWriteFreq(PWM_FREQUENCY);
    analogWriteRange(1023);  // 10-bit PWM for ESP8266
    
    // Connect to WiFi
    Serial.print(F("Connecting to WiFi"));
    
    // Uncomment for static IP
    // WiFi.config(staticIP, gateway, subnet, dns);
    
    WiFi.begin(wifi_ssid, wifi_password);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(F("."));
    }
    
    Serial.println(F(""));
    Serial.println(F("WiFi Connected!"));
    Serial.print(F("IP Address: "));
    Serial.println(WiFi.localIP());
    
    // Setup web server routes
    server.on("/", handleRoot);
    server.on("/status", handleStatus);
    server.on("/toggleMode", handleToggleMode);
    server.on("/setSpeed", handleSetSpeed);
    
    // Setup OTA update
    httpUpdater.setup(&server, "/update", ota_username, ota_password);
    
    // Start server
    server.begin();
    Serial.println(F("HTTP Server started"));
    Serial.println(F("==================================="));
}

// ============== MAIN LOOP ==============
void loop() {
    unsigned long currentTime = millis();
    
    // Handle web server requests
    server.handleClient();
    
    // Read temperature at specified intervals
    if (currentTime - lastTempReadTime >= TEMP_READ_INTERVAL) {
        lastTempReadTime = currentTime;
        readTemperature();
        calculateFanSpeed();
        controlFan();
        printStatus();
    }
}

// ============== READ TEMPERATURE FUNCTION ==============
void readTemperature() {
    // Read analog value from LM35 sensor
    int adcValue = analogRead(TEMP_SENSOR_PIN);
    
    // Convert ADC value to voltage
    float voltage = (adcValue * VREF) / ADC_MAX_VALUE;
    
    // Convert voltage to temperature (LM35: 10mV per degree Celsius)
    float temperature = (voltage * 100.0) + TEMP_CALIBRATION;
    
    // Apply smoothing (simple moving average)
    currentTemperature = (currentTemperature * 0.7) + (temperature * 0.3);
}

// ============== CALCULATE FAN SPEED FUNCTION ==============
void calculateFanSpeed() {
    // If in manual mode, use manual speed
    if (manualMode == 1) {
        fanSpeed = map(manualSpeed, 0, 100, 0, FAN_SPEED_MAX);
        return;
    }
    
    // Automatic mode - calculate based on temperature
    // Check if temperature is below minimum threshold
    if (currentTemperature < TEMP_MIN) {
        fanSpeed = 0;  // Turn off fan
    } 
    // Check if temperature is above maximum threshold
    else if (currentTemperature >= TEMP_MAX) {
        fanSpeed = FAN_SPEED_MAX;  // Full speed
    } 
    // Calculate proportional speed for intermediate temperatures
    else {
        // Map temperature range to fan speed range
        float tempRange = TEMP_MAX - TEMP_MIN;
        float speedRange = FAN_SPEED_MAX - FAN_SPEED_MIN;
        
        // Calculate percentage through the temperature range
        float percentage = (currentTemperature - TEMP_MIN) / tempRange;
        
        // Calculate fan speed
        fanSpeed = FAN_SPEED_MIN + (percentage * speedRange);
    }
}

// ============== CONTROL FAN FUNCTION ==============
void controlFan() {
    // Only update fan speed if there's a significant change
    if (abs(fanSpeed - analogRead(TRIAC_GATE_PIN)) > 10) {
        analogWrite(TRIAC_GATE_PIN, fanSpeed);
    }
}

// ============== PRINT STATUS FUNCTION ==============
void printStatus() {
    Serial.print(F("Temperature: "));
    Serial.print(currentTemperature, 1);
    Serial.print(F("°C | Fan Speed: "));
    Serial.print(map(fanSpeed, 0, 1023, 0, 100));
    Serial.print(F("% | Mode: "));
    Serial.println(manualMode == 1 ? F("Manual") : F("Auto"));
}

// ============== WEB SERVER HANDLERS ==============
void handleRoot() {
    String html = FPSTR(index_html);
    html.replace("%TEMP%", String(currentTemperature, 1));
    html.replace("%SPEED%", String(map(fanSpeed, 0, 1023, 0, 100)));
    html.replace("%MODE%", manualMode == 1 ? "Manual" : "Automatic");
    html.replace("%MANUAL_CHECKED%", manualMode == 1 ? "checked" : "");
    html.replace("%MANUAL_SPEED%", String(manualSpeed));
    html.replace("%TIME%", String(millis() / 1000) + "s");
    server.send(200, "text/html", html);
}

void handleStatus() {
    String status = String(currentTemperature, 1) + "," + String(map(fanSpeed, 0, 1023, 0, 100));
    server.send(200, "text/plain", status);
}

void handleToggleMode() {
    manualMode = !manualMode;
    if (manualMode == 0) {
        Serial.println(F("Switched to Automatic Mode"));
    } else {
        Serial.println(F("Switched to Manual Mode"));
    }
    server.send(200, "text/plain", manualMode == 1 ? "Manual" : "Auto");
}

void handleSetSpeed() {
    if (server.hasArg("s")) {
        manualSpeed = server.arg("s").toInt();
        manualSpeed = constrain(manualSpeed, 0, 100);
        Serial.print(F("Manual speed set to: "));
        Serial.println(manualSpeed);
    }
    server.send(200, "text/plain", "OK");
}

// ============== HELPER FUNCTIONS ==============
float getTemperature() {
    return currentTemperature;
}

int getFanSpeed() {
    return fanSpeed;
}

int getMode() {
    return manualMode;
}

// ============== END OF CODE ==============
/**
 * Smart Fan Speed Controller - Keeping You Cool with IoT
 * Created with ❤️ by Francis Masanja
 * masanjafrancis5-at-gmail.com
 */
