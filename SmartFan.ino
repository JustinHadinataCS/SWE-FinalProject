// Laptop Temperature-Controlled Cooling System
// Reads DHT22 temperature and automatically adjusts fan speed

#include "DHT.h"

// Pin definitions
#define DHTPIN 2        // DHT22 data pin connected to D2
#define FAN_PIN 9       // MOSFET signal pin connected to D9
#define DHTTYPE DHT22   // DHT22 sensor type

// Temperature thresholds (in Celsius) - adjust these to your preference
#define TEMP_OFF 30      // Below this: fan OFF
#define TEMP_LOW 35      // At this temp: fan starts (low speed)
#define TEMP_MEDIUM 45   // At this temp: medium speed
#define TEMP_HIGH 55     // At this temp: high speed
#define TEMP_MAX 65      // At this temp: maximum speed

// Initialize DHT sensor
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  // Start serial communication
  Serial.begin(9600);
  Serial.println("===================================");
  Serial.println("Laptop Cooling System - Starting");
  Serial.println("===================================");
  
  // Initialize DHT sensor
  dht.begin();
  
  // Set fan pin as output
  pinMode(FAN_PIN, OUTPUT);
  
  // Start with fan off
  analogWrite(FAN_PIN, 0);
  
  Serial.println("System ready!");
  Serial.println("Temperature thresholds:");
  Serial.print("  Fan OFF: Below ");
  Serial.print(TEMP_OFF);
  Serial.println("°C");
  Serial.print("  Fan LOW: ");
  Serial.print(TEMP_LOW);
  Serial.println("°C - 44°C");
  Serial.print("  Fan MEDIUM: ");
  Serial.print(TEMP_MEDIUM);
  Serial.println("°C - 54°C");
  Serial.print("  Fan HIGH: ");
  Serial.print(TEMP_HIGH);
  Serial.println("°C - 64°C");
  Serial.print("  Fan MAX: Above ");
  Serial.print(TEMP_MAX);
  Serial.println("°C");
  Serial.println("===================================\n");
  
  delay(2000);
}

void loop() {
  // Read temperature and humidity
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  // Check if readings failed
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("ERROR: Failed to read from DHT sensor!");
    delay(2000);
    return;
  }
  
  // Calculate fan speed based on temperature
  int fanSpeed = calculateFanSpeed(temperature);
  
  // Set fan speed
  analogWrite(FAN_PIN, fanSpeed);
  
  // Display information
  Serial.print("Temp: ");
  Serial.print(temperature, 1);
  Serial.print("°C | Humidity: ");
  Serial.print(humidity, 1);
  Serial.print("% | Fan: ");
  Serial.print((fanSpeed * 100) / 255);
  Serial.print("% (");
  Serial.print(fanSpeed);
  Serial.print("/255) | Status: ");
  Serial.println(getFanStatus(fanSpeed));
  
  // Wait 2 seconds before next reading
  delay(2000);
}

// Function to calculate fan speed based on temperature
int calculateFanSpeed(float temp) {
  int speed = 0;
  
  if (temp < TEMP_OFF) {
    // Too cool - fan off
    speed = 0;
    
  } else if (temp < TEMP_LOW) {
    // Slightly warm - very low speed (just starting)
    speed = map(temp, TEMP_OFF, TEMP_LOW, 0, 64);
    
  } else if (temp < TEMP_MEDIUM) {
    // Getting warm - low to medium speed
    speed = map(temp, TEMP_LOW, TEMP_MEDIUM, 64, 128);
    
  } else if (temp < TEMP_HIGH) {
    // Hot - medium to high speed
    speed = map(temp, TEMP_MEDIUM, TEMP_HIGH, 128, 200);
    
  } else if (temp < TEMP_MAX) {
    // Very hot - high to max speed
    speed = map(temp, TEMP_HIGH, TEMP_MAX, 200, 255);
    
  } else {
    // Extremely hot - maximum speed
    speed = 255;
  }
  
  return speed;
}

// Function to get fan status description
String getFanStatus(int speed) {
  if (speed == 0) {
    return "OFF";
  } else if (speed < 64) {
    return "VERY LOW";
  } else if (speed < 128) {
    return "LOW";
  } else if (speed < 200) {
    return "MEDIUM";
  } else if (speed < 255) {
    return "HIGH";
  } else {
    return "MAXIMUM";
  }
}
