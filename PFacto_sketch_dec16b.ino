const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9

const int numReadings = 10; // Number of readings to include in the moving average
int readings[numReadings];   // Array to hold the pressure readings
int index = 0;              // Index of the current reading in the array
float movingAverage = 0;    // Variable to store the moving average


// Pressure threshold and limit for closing the valve
const float pressureThreshold = 30.0;
const float pressureLimit = 90.0;

//// Variable to store the last pressure reading
//float lastPressure = 0;
//
//// Function to calculate the differential pressure using four readings after the threshold pressure
//float caldiffPressure(int readings[]) {
//  // Initialize the differential pressure variable
//  float differentialPressure = 0;
//
//  // Iterate through the readings array
//  for (int i = 0; i < 4; i++) {
//    // Add the pressure to the differential pressure
//    differentialPressure += readings[i];
//  }
//
//  // Divide the diffrential pressure by pressureThreshold to get the pressure factor
//  differentialPressure /= pressureThreshold;
//
//  // Return the differential pressure
//  return differentialPressure;
//}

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

  // Add the pressure readings from the sensor to the array
  int readings[index] = { pressureRead };

  //Increment the index
  index++;

  //Reset the index to 0 if it reaches the end of the array
  if(index >= numReadings){
    index =0;
  }

    // Initialize the sum of the readings to 0
   int sum = 0;

     // Iterate through the readings array
     for (int i = 0; i < numReadings; i++) {
      // Add the pressure reading to the sum
          sum += readings[i];
    }

     // Calculate the moving average by dividing the sum by the number of readings
     movingAverage = (float)sum / numReadings;
     int movingAverageInt = int(movingAverage);



  // Calculate the differential pressure
  //float differentialPressure = caldiffPressure(readings);

  if (movingAverage <= pressureLimit) {   
    digitalWrite(solenoidPin,HIGH);
  }else
  {
  switch (movingAverageInt) {
  case 30:
    if (movingAverage >= pressureThreshold ) {
      digitalWrite(solenoidPin,HIGH);
    }
    break;
  case 31:
    if (movingAverage < pressureThreshold) {
      digitalWrite(solenoidPin,LOW);
    }
    break;
  case 32:
    digitalWrite(solenoidPin,LOW);
    break;
  case 33:
    digitalWrite(solenoidPin,LOW);
    break;
  case 34:
    digitalWrite(solenoidPin,LOW);
    break;
  default:
    digitalWrite(solenoidPin,LOW);
    break;
}
  }

//  // If the pressure is below the limit, check if it is below the limit or below the limit plus the last pressure reading
//  if (pressureRead <= pressureLimit) {
//    // If the pressure is above the threshold, turn the solenoid on and update the last pressure reading
//    if (pressureRead >= pressureThreshold) {
//      digitalWrite(solenoidPin, HIGH);
//      
//    }
//    // If the pressure is above the threshold and below the limit plus the last pressure reading, turn the solenoid off
//    else if (pressureRead <= pressureThreshold  || pressureRead <=lastPressure + pressureThreshold ) {
//      digitalWrite(solenoidPin, LOW);
//      lastPressure = differentialPressure;
//    }else if (pressureRead >= pressureThreshold + lastPressure || pressureRead >= lastPressure * 8){
//      digitalWrite(solenoidPin,LOW);
//    }
//  }
//  // Otherwise, the pressure is below the threshold, so turn the solenoid
//  else {
//    digitalWrite(solenoidPin, LOW);
//  }
  //Pressure Readings on presented on Serial Monitor
  Serial.print("Pressure : ");
  Serial.print(pressureRead);
  Serial.println(" PSI");
}
