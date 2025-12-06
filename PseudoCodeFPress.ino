// Declare and initialize all variables
const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
const int solenoidPin = 9;        // Solenoid valve is connected to digital pin 9
boolean solenoidState = true;   // check whether the valve is closed
//boolean solenoidOpened = true;   // check whether the valve is opened

const int numReadings = 10; // Number of readings to include in the moving average
int readings[numReadings];   //Array to hold the pressure readings
int index = 0;              // Index of the current reading in the array
int sum = 0;               // Variable to store the sum of pressure values
float voltage;              // Variable to store the voltage
float pressureVal;            // Variable to convert pressure into PSI
int presssureRead = 0;            // Variable to store final gauge pressure
// guage pressure
int pressure ;
int  state =0;                    //state to return 1 for on or 0 for off
int val = 0;
int old_val = 0;
 
// compressor pressure
int comPressure = 0;             //Variable to store Compressor Pressure
// stop pressure
 const int pressureStop = 60;

 
void setup() {
  // put your setup code here, to run once:
  
  // set up pins instantiate variable if needed
  pinMode(solenoidPin,OUTPUT);
  pinMode(pressureSensorPin, INPUT);

  //Initialize serial communication for debugging
  Serial.begin(9600);

}

void loop() {
  // read from analog pin for the pressure sensor value
  int pressure = analogRead(pressureSensorPin);

// convert analog reading to pressure
  float voltage = (5.0/1023.0)*pressure;                     //Convert the pressure reading to a voltage value

 // Convert the voltage to a pressure reading in PSI
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);

   // Add the pressure reading to the array
  readings[index] = pressureRead;

  // Increment the index
  index++;

  // Reset the index to 0 if it reaches the end of the array
  if(index >= numReadings){
    index = 0;
  }

  // Initialize the sum of the readings to 0
  sum = 0;

  // Iterate through the readings array
  for (int i = 0; i < numReadings; i++) {
    // Add the pressure reading to the sum
    sum += readings[i];
  }

  // Calculate the average pressure
  int avgPressure = sum / numReadings;

comPressure = avgPressure  ;    // Calculate the compressor pressure

if (pressureRead < pressureStop){
  val = LOW;
   solenoidState = false;
}else if(comPressure == pressureStop) {
   val = LOW; 
}else {
   val = HIGH;
}

 

//check if there is a transition
if ((val ==HIGH)&& (old_val== LOW)){
  //comPressure = pressureRead - comPressure;
  solenoidState = true;
  //delay(1000); 
  
}
 //delay(10000);
old_val = val;
//pressureRead = avgPressure; //val is now old,let's store it

if (solenoidState== true){
  digitalWrite(solenoidPin,HIGH); // turn the solenoid ON
  delay (7000);
}else {
  digitalWrite(solenoidPin,LOW);
}
// if ((val ==LOW) && (old_val ==HIGH)){
//  
//  solenoidState ==false;
// }

  // check pressure and find out if its is greater than our stop pressure value
//  if (pressureRead > pressureStop){
//    // if it is then open the valve
//     return digitalWrite(solenoidPin,HIGH);
//     delay(100);
//   // it this sum is greater then keep the valve open 
//  }else if (avgPressure < pressureStop ){ 
//    //check if the pressure reading has become less than a stop pressure value    
//     comPressure = avgPressure ; 
//      // Check if the compressor pressure is greater than the average pressure 
//   if (comPressure + 15 > pressureStop ) {
//      // If it is, keep the solenoid valve open
//        return  digitalWrite(solenoidPin,HIGH);
//   }else if ( pressureRead < pressureStop ){           
//        //if it is , keep the solenoid valve open
//        return digitalWrite(solenoidPin,LOW);
//    }else{
//        //If it is not,close the solenoid valve
//        digitalWrite(solenoidPin,LOW);
//         }
//    }
//     if (pressureRead > pressureStop) {
//        if (currentAction == OPEN_VALVE) {
//            return PRESSURE_BELOW_STOP;
//        } else {
//            return PRESSURE_ABOVE_STOP;
//        }
//    } else if (currentState == PRESSURE_ABOVE_STOP) {
//        if (currentAction == OPEN_VALVE) {
//            return PRESSURE_BELOW_STOP;
//        } else {
//            return PRESSURE_ABOVE_STOP;
//        }
//         }else {
//        if (currentAction == CLOSE_VALVE) {
//            return PRESSURE_BELOW_STOP;
//        } else {
//            return PRESSURE_ABOVE_STOP;
//        }
//    } 
// if it is less than check if the sum of the current pressure reading and  some constant is greater than our stop pressure value

// if it is less then close the valve
////Pressure Readings on presented on Serial Monitor
//  Serial.print("Pressure : ");
//  Serial.print(pressureRead);
//  Serial.println(" PSI");
  }


//void convert_to_psi(){
//  int pressure = analogRead(pressureSensorPin);
//  // convert analog reading to pressure
//  float voltage = (5.0/1023.0)*pressure;                     //Convert the pressure reading to a voltage value
//
// // Convert the voltage to a pressure reading in PSI
//  float pressureVal = 33.906 * voltage - 20.318;
//  int pressureRead = int(pressureVal);
//  return pressureRead;
//}
//
//int avgPRESSURE(){
//    // Add the pressure reading to the array
//  readings[index] = pressureRead;
//
//  // Increment the index
//  index++;
//
//  // Reset the index to 0 if it reaches the end of the array
//  if(index >= numReadings){
//    index = 0;
//  }
//
//  // Initialize the sum of the readings to 0
//  sum = 0;
//
//  // Iterate through the readings array
//  for (int i = 0; i < numReadings; i++) {
//    // Add the pressure reading to the sum
//    sum += readings[i];
//  }

//  // Calculate the average pressure
//  int avgPressure = sum / numReadings;
//  return avgPressure;
//}

  /*
   * set threshold 
   * Read the pressure 
   * convert to voltage then to psi
   * if psi_value is greater than threhsold then solenoid should open
   * else close
   * */

//const THRESHOLD = 60; 
//int convert_to_psi();
//int sensorValue = analogRead();
//int pressureValue;
//pressureValue = convert_to_psi(sensorValue);
//
////conditions
//if (pressureValue < THRESHOLD){
//  //CLOSE
//}
//
//else {
//  // open
//}
   
