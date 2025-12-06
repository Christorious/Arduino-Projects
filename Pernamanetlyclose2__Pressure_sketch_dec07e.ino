const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9

// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

// Flag to track if the solenoid has been closed
bool solenoidClosed = false;

void setup() {
  // Set the solenoid pin to be an output
  pinMode(solenoidPin, OUTPUT);
  pinMode(pressureSensorPin, INPUT);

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

  // If the pressure is equal to the threshold and the solenoid has not been closed, turn the solenoid off and set the flag
  if (pressureRead == pressureThreshold && !solenoidClosed) {
    digitalWrite(solenoidPin, LOW);
    solenoidClosed = true;
  }
  // If the pressure is above the threshold and below the limit, turn the solenoid on
  else if (pressureRead >= pressureThreshold && pressureRead <= pressureLimit && solenoidClosed) {
    digitalWrite(solenoidPin, HIGH);
  }
  // If the pressure is below the threshold, turn the solenoid off
  else if (pressureRead < pressureThreshold) {
    digitalWrite(solenoidPin, LOW);
  }
  // Otherwise, the pressure is above the limit and the solenoid has not been closed, so do nothing

   // Print the current pressure value
    Serial.print("Pressure: ");
    Serial.print(pressureRead);
    Serial.println(" PSI");
}
