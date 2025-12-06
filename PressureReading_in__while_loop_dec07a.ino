const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9

// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

// Flag to track if the solenoid has been closed
bool solenoidClosed = false;

// Function to calculate the differential pressure using four readings after the threshold pressure
float calcDiffPressure(int readings[]) {
  // Initialize the differential pressure variable
  float differentialPressure = 0;

  // Iterate through the readings array
  for (int i = 0; i < 4; i++) {
    // Add the pressure to the differential pressure
    differentialPressure += readings[i];
  }

  // Divide the differential pressure by 4 to get the average
  differentialPressure /= 4;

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

  // Print the current pressure value
  Serial.print("Pressure: ");
  Serial.print(pressureRead);
  Serial.println(" PSI");

  // Read four pressure readings from the sensor
  int readings[4] = {
    pressureRead,
    pressureRead,
    pressureRead,
    pressureRead
  };

  // Calculate the differential pressure
  float differentialPressure = calcDiffPressure(readings);

  // If the pressure is above the threshold and below the limit, turn the solenoid on
  if (pressureRead >= pressureThreshold && pressureRead <= pressureLimit) {
    digitalWrite(solenoidPin, HIGH);
  }
  // If the pressure is below the threshold, turn the solenoid off
  else if (pressureRead <= pressureThreshold && !solenoidClosed && differentialPressure <= pressureThreshold) {
    digitalWrite(solenoidPin, LOW);
    solenoidClosed = true;
  }
  // Otherwise, the pressure is above the limit, so check if the last four readings were within the range
  else {
    // Count the number of readings within the range
    int count = 0;
    for (int i = 0; i < 4; i++) {
      if (readings[i] >= pressureThreshold && readings[i] <= pressureLimit) {
        count++;
      }
    }

    // If all four readings were within the range, turn the solenoid off
    if (count == 4) {
      digitalWrite(solenoidPin, LOW);
      solenoidClosed = true;

    }else {
      //the code should do nothing
      digitalWrite(solenoidPin, LOW);
    }
    }
  }

  
