#include <DS3232RTC.h> // Include the library for the real time clock

const int switchPin = 2;   // Switch is connected to digital pin 2
const int solenoidPin = 9; // Solenoid valve is connected to digital pin 9

// Variable to store the current time
time_t currentTime;

// Variable to store the time the switch was last turned on
time_t switchOnTime;

// Variable to store the time the switch was last turned off
time_t switchOffTime;

// Variable to keep track of whether the switch is currently on or off
bool switchState = LOW;

// Variable to keep track of whether the solenoid valve should be open or closed
bool solenoidState = LOW;

// Variable to keep track of whether data has been recorded today
bool dataRecordedToday = false;

void setup() {
  // Set the switch pin to be an input
  pinMode(switchPin, INPUT);

  // Set the solenoid pin to be an output
  pinMode(solenoidPin, OUTPUT);

  // Initialize the real time clock
  RTC.begin();

  // Set the current time to the time stored in the real time clock
  currentTime = RTC.get();

  // Initialize serial communication for debugging
  Serial.begin(9600);
}

void loop() {
  // Read the switch state
  int switchReading = digitalRead(switchPin);

  // Update the current time
  currentTime = RTC.get();

  // Check if the switch state has changed
  if (switchReading != switchState) {
    // Update the switch state
    switchState = switchReading;

    // Check if the switch has been turned on
    if (switchReading == HIGH) {
      // Update the switch on time
      switchOnTime = currentTime;

      // Signal the solenoid valve to open
      solenoidState = HIGH;
      digitalWrite(solenoidPin, solenoidState);
    } else {
      // Update the switch off time
      switchOffTime = currentTime;

      // Signal the solenoid valve to close
      solenoidState = LOW;
      digitalWrite(solenoidPin, solenoidState);
    }
  }

  // Check if the switch has been on for 10 hours
  if (switchState == HIGH && difftime(currentTime, switchOnTime) >= 36000) {
    // Signal the solenoid valve to close
    solenoidState = LOW;
    digitalWrite(solenoidPin, solenoidState);
  }

  // Check if it's a new day
  if (day(currentTime) != day(switchOnTime)) {
    // Record the data
    dataRecordedToday = true;
    recordData();
  }

  // Check if it's a new day and the data has not been recorded yet
  if (day(currentTime) != day(switchOnTime) && !dataRecordedToday) {
    // Record the data
    recordData();
  }

  // Print the current time, switch state, and solenoid state to the serial monitor for debugging
Serial.print("Current time: ");
Serial.println(ctime(&currentTime));
Serial.print("Switch state: ");
Serial.println(switchState);
Serial.print("Solenoid state: ");
Serial.println(solenoidState);
Serial.println();

// Wait for 1 second before reading the switch state again
delay(1000);
}

// Function to record the data
void recordData() {
EEPROM.writeLong(lastSwitchOnTimeAddress, lastSwitchOnTime); // Store the last switch on time in EEPROM
// Calculate the total time the switch was on
  int totalTimeOn = (int)difftime(switchOffTime, switchOnTime);

  // Write the data to the serial port in a format that can be easily parsed
  Serial.print(year(currentTime));
  Serial.print("/");
  Serial.print(month(currentTime));
  Serial.print("/");
  Serial.print(day(currentTime));
  Serial.print(",");
  Serial.print(totalTimeOn);
  Serial.println();
  Serial.println("Data recorded!");
  Serial.println();

// Reset the data recorded today flag
dataRecordedToday = false;
}
