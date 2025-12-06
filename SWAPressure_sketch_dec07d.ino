//Set up the pressure sensor and solenoid valve
const int sensorPin = A0;
const int solenoidPin = 9;

// Set the number of readings to take for the moving average
const int numReadings = 10;

// Create arrays to store the readings and the weights
int readings[numReadings];
int weights[numReadings];

// Set the total weight to 0
int totalWeight = 0;

// Set the current index to 0
int currentIndex = 0;

void setup() {
  // Set the solenoid pin as an output
  pinMode(solenoidPin, OUTPUT);
  //Set the pressure sensor to an input
  pinMode(sensorPin,INPUT);
}

void loop() {
  // Read the pressure sensor value
  int sensorValue = analogRead(sensorPin);

  // Calculate the moving average
  int movingAverage = 0;
  for (int i = 0; i < numReadings; i++) {
    movingAverage += readings[i] * weights[i];
    totalWeight += weights[i];
  }
  movingAverage /= totalWeight;

  // Update the readings and weights arrays
  readings[currentIndex] = sensorValue;
  weights[currentIndex] = currentIndex + 1;
  totalWeight += currentIndex + 1;

  // Increment the current index and wrap around if necessary
  currentIndex = (currentIndex + 1) % numReadings;

  // If the pressure is above a certain threshold, open the solenoid valve
  if (movingAverage > 400) {
    digitalWrite(solenoidPin, HIGH);
  }
  // Otherwise, close the solenoid valve
  else {
    digitalWrite(solenoidPin, LOW);
  }

  // Wait a short time before taking the next reading
  delay(100);
}
Set up the pressure sensor and solenoid valve
const int sensorPin = A0;
const int solenoidPin = 8;

// Set the number of readings to take for the moving average
const int numReadings = 10;

// Create arrays to store the readings and the weights
int readings[numReadings];
int weights[numReadings];

// Set the total weight to 0
int totalWeight = 0;

// Set the current index to 0
int currentIndex = 0;

void setup() {
  // Set the solenoid pin as an output
  pinMode(solenoidPin, OUTPUT);
}

void loop() {
  // Read the pressure sensor value
  int sensorValue = analogRead(sensorPin);

  // Calculate the moving average
  int movingAverage = 0;
  for (int i = 0; i < numReadings; i++) {
    movingAverage += readings[i] * weights[i];
    totalWeight += weights[i];
  }
  movingAverage /= totalWeight;

  // Update the readings and weights arrays
  readings[currentIndex] = sensorValue;
  weights[currentIndex] = currentIndex + 1;
  totalWeight += currentIndex + 1;

  // Increment the current index and wrap around if necessary
  currentIndex = (currentIndex + 1) % numReadings;

  // If the pressure is above a certain threshold, open the solenoid valve
  if (movingAverage > 400) {
    digitalWrite(solenoidPin, HIGH);
  }
  // Otherwise, close the solenoid valve
  else {
    digitalWrite(solenoidPin, LOW);
  }

  // Wait a short time before taking the next reading
  delay(100);
}
