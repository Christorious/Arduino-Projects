//Set up the pressure sensor and solenoid valve
const int sensorPin = A0;
const int solenoidPin = 9;

//set to track if the solenoid has been closed
bool solenoidClosed = false;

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
 while (!solenoidClosed){ if (pressureRead >= pressureThreshold && pressureRead <= pressureLimit) {
    digitalWrite(solenoidPin, HIGH);
     
} 
// if the pressure is below the threshold and even 3 points above the threshold the solenoid valve should close
else if (pressureRead < pressureThreshold && pressureRead <= pressureThreshold ) {
    //pressureRead = 0;
    digitalWrite(solenoidPin, LOW);
    solenoidClosed = true;
} 
// if the pressure is equal to threshold plus 3 the solenoid valve should close
else if (pressureRead <= pressureThreshold + 3&& pressureRead >= pressureLimit) {
    //pressureRead = 0;
    digitalWrite(solenoidPin, LOW);
    solenoidClosed = true;
}


}
//prints the current pressure Value in the serial monitor
  Serial.print("Pressure: ");
  Serial.print(pressureRead);
  Serial.println(" PSI");
  
  
}
