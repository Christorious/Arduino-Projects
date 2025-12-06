//Set up the pressure sensor and solenoid valve
const int sensorPin = A0;
const int solenoidPin = 9;

// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

bool solenoidClose = false;

void setup() {
  // Set the solenoid pin as an output
  pinMode(solenoidPin, OUTPUT);
  pinMode(sensorPin, INPUT);
  Serial.begin(9600);
}
void loop() {
  // Read the pressure sensor value
  int sensorValue = analogRead(sensorPin);

  // Convert the pressure reading to a voltage value
  float voltage = (5.0 / 1023.0) * sensorValue;

  // Convert the voltage to a pressure reading in PSI
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);
  // Print the current pressure value
  Serial.print("Pressure: ");
  Serial.print(pressureRead);
  Serial.println(" PSI");

  if (pressureRead >= pressureThreshold && pressureRead <= pressureLimit) {
    digitalWrite(solenoidPin, HIGH);
  } else if (pressureRead < pressureThreshold || pressureRead > pressureLimit) {
    // If the pressure reading is below the threshold or above the limit,
    // break out of the loop
    while (!solenoidClose){
      digitalWrite(solenoidPin,LOW);
      break;
    };
    }
    //
  }
