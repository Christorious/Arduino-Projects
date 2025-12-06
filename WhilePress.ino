const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9; // Solenoid valve is connected to digital pin 9

int pressureThreshold = 30; // Pressure threshold for closing the valve
float pressureLimit = 90; // Pressure high limit for closing the valve
// Create variable to store pressure readings 
 float oldpressureRead1 = 0;
 float oldpressureRead2 = 0;
void setup() {
  // Set the solenoid pin to be an output
  pinMode(solenoidPin, OUTPUT);
  pinMode(pressureSensorPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Read the pressure sensor
  float pressure = analogRead(pressureSensorPin);
    //float pressureRead = map(pressure,0,1023,0,150); //map pressure to psi range(0-150psi)
  // Calculate the voltage and pressure values
  float voltage = (5./1023.) * pressure;
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);
   
  //Smooth the pressure reading using a moving average filter
   pressureRead =(pressureRead + oldpressureRead1 + oldpressureRead2)/3;
   //SMOOTH THE PRESSURE READING USING A WEIGHTED MOVING AVERAGE FILTER 
   //pressureRead =0.6*pressureRead + 0.3*oldpressureRead1 + 0.1*oldpressureRead2)/3;
   
   //Store the current pressure reading for the next iteration
   oldpressureRead2 = oldpressureRead1;
   oldpressureRead1 = pressureRead;
   
   
  // Keep checking the pressure value until it is above the threshold and below the limit
  while (pressureRead >= pressureThreshold && pressureRead <= pressureLimit) {
    // Check if a certain condition is met, and turn off the solenoid if it is
    if ((pressureRead<pressureThreshold )||(pressureRead == pressureThreshold )) {
      digitalWrite(solenoidPin, LOW);
      break;
    }

    // Turn ON the solenoid
    digitalWrite(solenoidPin, HIGH);

    // Read the pressure sensor again and update the pressureRead variable
    pressure = analogRead(pressureSensorPin);
    voltage = (5./1023.) * pressure;
    pressureRead = 33.906 * voltage - 20.318;
  
    // Print the current pressure value
    Serial.print("Pressure: ");
    Serial.print(pressureRead);
    Serial.println(" PSI");
  }

  // When the pressure is not within the desired range, turn off the solenoid
  digitalWrite(solenoidPin, LOW);

 
}
