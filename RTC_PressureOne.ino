#include <Wire.h>
#include <RTClib.h>

const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9
const int switchPin = 8;          // Switch is connected to digital pin 8

// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

// Variable to store the last pressure reading
float lastPressure = 0;

// Variables to store the switch state and switch on time
bool switchState = false;
unsigned long switchOnTime = 0;

// Variable to store the moving average of pressure readings
float movingAverage = 0;

// Create an instance of the RTC library
RTC_DS3232 rtc;

// Function to calculate the moving average of pressure readings
float calcMovingAverage(float pressure) {
  // Shift the moving average to the left
  movingAverage -= movingAverage / 10;
  // Add the new pressure reading to the moving average
  movingAverage += pressure / 10;
  // Return the moving average
  return movingAverage;
}

void setup() {
  // Set the solenoid and switch pins to be inputs/outputs
  pinMode(solenoidPin, OUTPUT);
  pinMode(pressureSensorPin, INPUT);
  pinMode(switchPin, INPUT);
  
  // Initialize the RTC
  rtc.begin();
  
  // Initialize serial communication for debugging
  Serial.begin(9600);
}

void loop() {
  // Read the pressure sensor value
  int pressure = analogRead(pressureSensorPin);

  // Convert the pressure reading to a voltage value
  float voltage = (5.0 / 1023.0) * pressure;

  // Convert the voltage to a pressure reading in PSI
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);

  // Calculate the moving average of pressure readings
  float avgPressure = calcMovingAverage(pressureRead);

  // Check if the switch is on
  if (digitalRead(switchPin) == HIGH) {
    if (!switchState) {
      // Save the switch on time if it's the first time the switch is on
      switchOnTime = millis();
    }
    switchState = true;
  } else {
    switchState = false;
  }

  // Check if the switch has been on for more than 10 hours
  if (switchState && (millis() - switchOnTime) / (1000 * 60 * 60) >= 10) {
    // Get the current time from the RTC
    DateTime now = rtc.now();

    // Print the current time and pressure reading to the serial monitor
    Serial.print(now.year(), DEC);
    Serial.print('/');
    Serial.print(now.month(), DEC);
    Serial.print('/');
    Serial.print(now.day(), DEC);
    Serial.print(" ");
    Serial.print(now.hour(), DEC);
    Serial.print(':');
    Serial.print(now.minute(), DEC);
    Serial.print(':');
    Serial.print(now.second(), DEC);
    Serial.print("    Pressure: ");
    Serial.print(avgPressure);
    Serial.println(" PSI");
    // here you can store the data on SD card or other method
    //Reset the switch on time
    switchOnTime = millis();
  
   }
} 
