// Declare and initialize all variables
const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9

const int numReadings = 10; // Number of readings to include in the moving average
int readings[numReadings];   //Array to hold the pressure readings
int index = 0;              // Index of the current reading in the array
int sum;                    // Variable to store the sum of pressure values
float voltage;              // Variable to store the voltage
float pressureVal;            // Variable to convert pressure into PSI
int pressureRead;            // Variable to store final gauge pressure

// compressor pressure
int comPressure;             //Variable to store Compressor Pressure
// stop pressure
const int pressureStop = 60;

void setup() {
  // set up pins and instantiate variables if needed
  pinMode(solenoidPin,OUTPUT);
  pinMode(pressureSensorPin, INPUT);

  // Initialize serial communication for debugging
  Serial.begin(9600);

  // Initialize the sum of the readings to 0
  sum = 0;
}

void loop() {
  // read from analog pin for the pressure sensor value
  int pressure = analogRead(pressureSensorPin);

  // convert analog reading to pressure
  voltage = (5.0/1023.0)*pressure;                     //Convert the pressure reading to a voltage value

  // Convert the voltage to a pressure reading in PSI
  pressureVal = 33.906 * voltage - 20.318;
  pressureRead = int(pressureVal);

  // Add the pressure reading to the array
  readings[index] = pressureRead;

  // Increment the index
  index++;

  // Reset the index to 0 if it reaches the end of the array
  if(index >= numReadings){
    index = 0;
  // Initialize the sum of the readings to 0
  sum = 0;

  // Iterate through the readings array
  for (int i = 0; i < numReadings; i++) {
    // Add the pressure reading to the sum
    sum += readings[i];
  }

  // Calculate the average pressure
  int avgPressure = sum / numReadings;

  // Calculate the compressor pressure
  comPressure = avgPressure + 7;

  // Check if the compressor pressure is greater than the stop pressure
  if (comPressure > pressureRead) {
    // If it is, open the solenoid valve
    digitalWrite(solenoidPin,HIGH);
  } else {
    // If it is not, check if the compressor pressure is greater than the average pressure
    if (comPressure > pressureStop) {
      // If it is, keep the solenoid valve open
      digitalWrite(solenoidPin,HIGH);
    } else {
      // If it is not, close the solenoid valve
      digitalWrite(solenoidPin,LOW);
    }
  }
 }

 //Pressure Readings on presented on Serial Monitor
  Serial.print("Pressure : ");
  Serial.print(pressureRead);
  Serial.println(" PSI");
}
