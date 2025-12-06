const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9

// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

// Variable to store the last pressure reading
float lastPressure = 0;

// Function to calculate the differential pressure using four readings after the threshold pressure
float caldiffPressure(int readings[]) {
  // Initialize the differential pressure variable
  float differentialPressure = 0;

  // Iterate through the readings array
  for (int i = 0; i < 4; i++) {
    // Add the pressure to the differential pressure
    differentialPressure += readings[i];
  }

  // Divide the diffrential pressure by 4 to get the average
  differentialPressure /= pressureThreshold;

  // Return the differential pressure
  return differentialPressure;
}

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

  // Read four pressure readings from the sensor
  int readings[4] = {
    pressureRead,
    pressureRead,
    pressureRead,
    pressureRead
  };

  // Calculate the differential pressure
  float differentialPressure = caldiffPressure(readings);

  if (pressureRead <= pressureThreshold) {
  //lastPressure = differentialPressure;
  digitalWrite(solenoidPin, LOW);
  }
  // If the pressure is above the threshold and below the limit, turn the solenoid on and update the last pressure reading
   else if (pressureRead >= pressureThreshold && pressureRead <= pressureLimit) {
    digitalWrite(solenoidPin, HIGH);
   lastPressure = differentialPressure;
  }
  // If the pressure is above the threshold and below the limit plus the last pressure reading, turn the solenoid off
  else if (pressureRead >= pressureThreshold && pressureRead <= pressureThreshold + lastPressure) {
    digitalWrite(solenoidPin, LOW);
  }
  // Otherwise, the pressure is below the threshold or above the limit, so turn the solenoid off
  else {
    digitalWrite(solenoidPin, LOW);
  }

   //Pressure Readings on presented on Serial Monitor
  Serial.print("Pressure : ");
  Serial.print(pressureRead);
  Serial.println(" PSI");
  
}
