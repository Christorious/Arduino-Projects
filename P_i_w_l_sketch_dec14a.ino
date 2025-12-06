//Set up the pressure sensor and solenoid valve
const int sensorPin = A0;
const int solenoidPin = 9;


// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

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

  

//while the solenoid valve is open is true,the pressure must be above the threshold and below the pressure limit
 while (pressureRead > pressureThreshold && pressureRead<= pressureLimit){
     digitalWrite(solenoidPin,HIGH);
  }
  //prints the current pressure Value in the serial monitor
  Serial.print("Pressure: ");
  Serial.print(pressureRead);
  Serial.println(" PSI");
}
