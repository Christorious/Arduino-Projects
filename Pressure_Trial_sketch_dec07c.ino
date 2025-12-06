#define pressureThreshold 30 // Threshold pressure value in Pascals
#define solenoidPin 9 // Pin number for the solenoid valve
const int pressureSensorPin = A0;// Pressure sensor is connected to analog pin A0
float previousPressure = 0; // Variable to store the previous pressure reading
float currentPressure = 0; // Variable to store the current pressure reading
float pressureDifference = 0; // Variable to store the difference between the previous and current pressure readings

void setup() {
  // Set the solenoid pin as an output
  pinMode(solenoidPin, OUTPUT);
  pinMode(pressureSensorPin, INPUT);
  Serial.begin(9600);
}

void loop() {
   // Read the pressure sensor
  float pressure = analogRead(pressureSensorPin);

  float voltage = (5./1023.) * pressure;
  float currentPressure = 33.906 * voltage - 20.318;
  // Read the current pressure
 // currentPressure = readPressureSensor();

  // Calculate the difference between the previous and current pressure readings
  pressureDifference = abs(currentPressure - previousPressure);

  // If the difference between the previous and current pressure readings is greater than a certain value,
  // use a low-pass filter to smooth out the pressure readings
  if (pressureDifference > 10) {
    currentPressure = (previousPressure + currentPressure) / 2;
  }

  // If the current pressure is greater than or equal to the threshold value, turn off the solenoid valve
  if (currentPressure <= pressureThreshold) {
    digitalWrite(solenoidPin, LOW);
  }else {
    digitalWrite(solenoidPin,HIGH);
  }

  // Store the current pressure reading for use in the next iteration of the loop
  previousPressure = currentPressure;
}
