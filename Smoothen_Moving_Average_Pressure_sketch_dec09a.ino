//Set up the pressure sensor and solenoid valve
const int sensorPin = A0;
const int solenoidPin = 9;

// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;

// Set the number of readings to take for the moving average
const int numReadings = 10;

// Create arrays to store the readings and the weights
int readings[numReadings];
int weights[numReadings];

// Set the total weight to 0
int totalWeight = 0;

// Set the current index to 0
int currentIndex = 0;

// Flag to track if the solenoid has been closed
bool solenoidClosed = false;

// Function to calculate the differential pressure using four readings after the threshold pressure
float caldiffPressure(int readings[]) {
  // Initialize the differential pressure variable
  float differentialPressure = 0;

  // Iterate through the readings array
  for (int i = 0; i < totalWeight; i++) {
    // Add the pressure to the differential pressure
    differentialPressure += readings[i];
  }

  // Divide the diffrential pressure by 3 to get the average
  differentialPressure /= totalWeight;

  // Return the differential pressure
  return differentialPressure;
}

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
  
  // Calculate the moving average
  int movingAverage = 0;
  for (int i = 0; i < numReadings; i++) {
    movingAverage += readings[i] * weights[i];
    totalWeight += weights[i];
  }
  movingAverage /= totalWeight;

  // Update the readings and weights arrays
  readings[currentIndex] = pressureRead;
  weights[currentIndex] = currentIndex + 1;
  totalWeight += currentIndex + 1;

  // Increment the current index and wrap around if necessary
  currentIndex = (currentIndex + 1) % numReadings;


   // Calculate the differential pressure
  float differentialPressure = caldiffPressure(readings);


  // If the pressure is above a certain threshold, open the solenoid valve
  if (pressureRead >= 30 && pressureRead <= 90) {
    digitalWrite(solenoidPin, HIGH);
  }
  // Otherwise, close the solenoid valve
  else if(movingAverage == 30 && movingAverage < 30) {
    digitalWrite(solenoidPin, LOW);
  }

  // Print the current pressure value
    Serial.print("Pressure: ");
    Serial.print(pressureRead);
    Serial.println(" PSI");

  // Wait a short time before taking the next reading
  delay(100);
}
