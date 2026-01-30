/**
 * Smart Fan Speed Controller - Arduino UNO Source Code
 * 
 * Automatic fan speed control based on temperature readings
 * Created: Francis Masanja
 * Email: masanjafrancis5-at-gmail.com
 * Version: 1.0.0
 * 
 * Hardware: Arduino UNO, LM35 Temperature Sensor, TRIAC, Optocoupler
 * Platform: Arduino IDE
 */

// ============== INCLUDE LIBRARIES ==============

// ============== CONFIGURATION ==============

// Temperature Sensor Configuration (LM35)
#define TEMP_SENSOR_PIN A0        // LM35 output connected to A0
#define ADC_MAX_VALUE 1023.0      // 10-bit ADC maximum value
#define VREF 5.0                  // Arduino reference voltage
#define TEMP_CALIBRATION 0.0      // Temperature calibration offset

// Fan Control Configuration (TRIAC Control)
#define TRIAC_GATE_PIN 3          // TRIAC gate connected to pin 3 (PWM capable)
#define PWM_FREQUENCY 490         // PWM frequency in Hz

// Temperature Thresholds (in Celsius)
#define TEMP_MIN 20.0             // Minimum temperature for fan to turn on
#define TEMP_MAX 40.0             // Temperature at which fan runs at full speed
#define FAN_SPEED_MIN 50          // Minimum fan speed (0-255)
#define FAN_SPEED_MAX 255         // Maximum fan speed (0-255)

// Timing Configuration
#define TEMP_READ_INTERVAL 1000   // Read temperature every 1 second
#define SERIAL_BAUD 9600          // Serial monitor baud rate

// ============== GLOBAL VARIABLES ==============
float currentTemperature = 0.0;
float previousTemperature = 0.0;
int fanSpeed = 0;
unsigned long lastTempReadTime = 0;

// ============== SETUP FUNCTION ==============
void setup() {
    // Start serial communication
    Serial.begin(SERIAL_BAUD);
    Serial.println(F("==================================="));
    Serial.println(F("   Smart Fan Speed Controller"));
    Serial.println(F("   by Francis Masanja"));
    Serial.println(F("   Arduino Version 1.0.0"));
    Serial.println(F("==================================="));
    
    // Configure TRIAC control pin
    pinMode(TRIAC_GATE_PIN, OUTPUT);
    analogWrite(TRIAC_GATE_PIN, 0);  // Start with fan off
    
    // Set PWM frequency for better fan control
    // Note: Different Arduino boards may have different PWM frequencies
    // For Arduino UNO, pins 3 and 11 use ~490 Hz by default
    
    Serial.println(F("System Initialized!"));
    Serial.println(F("Monitoring temperature..."));
    Serial.println(F("==================================="));
}

// ============== MAIN LOOP ==============
void loop() {
    unsigned long currentTime = millis();
    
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
    if (abs(fanSpeed - analogRead(TRIAC_GATE_PIN)) > 5) {
        analogWrite(TRIAC_GATE_PIN, fanSpeed);
    }
}

// ============== PRINT STATUS FUNCTION ==============
void printStatus() {
    Serial.print(F("Temperature: "));
    Serial.print(currentTemperature, 1);
    Serial.print(F("°C | Fan Speed: "));
    Serial.print(map(fanSpeed, 0, 255, 0, 100));
    Serial.print(F("% (PWM: "));
    Serial.print(fanSpeed);
    Serial.println(F(")"));
}

// ============== HELPER FUNCTION - Get Temperature =========
float getTemperature() {
    return currentTemperature;
}

// ============== HELPER FUNCTION - Get Fan Speed ===========
int getFanSpeed() {
    return fanSpeed;
}

// ============== HELPER FUNCTION - Manual Fan Control =======
void setManualFanSpeed(int speed) {
    // Clamp speed to valid range
    speed = constrain(speed, 0, 255);
    fanSpeed = speed;
    analogWrite(TRIAC_GATE_PIN, fanSpeed);
}

// ============== END OF CODE ==============
/**
 * Smart Fan Speed Controller - Keeping You Cool
 * Created with ❤️ by Francis Masanja
 * masanjafrancis5-at-gmail.com
 */
