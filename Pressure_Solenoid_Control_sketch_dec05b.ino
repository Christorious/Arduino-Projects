const int pressureSensorPin = A0;// Pressure sensor is connected to analog pin A0
const int solenoidPin = 9; //Solenoid valve is connected to digital pin 9
float pressureThreshold = 30.;//Pressure threshold for closing the valve
float pressureLimit = 90.;//Pressure high limit for closing the valve
float voltage;
float pressureRead;


void setup() {
  //Set the solenoid pin to be an output
  pinMode(solenoidPin,OUTPUT);
  pinMode(pressureSensorPin,INPUT);
  Serial.begin(9600);
}

void loop() {
  while(true){
  //Read the pressure sensor valve
  float pressure = analogRead(pressureSensorPin);
  voltage =(5./1023.)*pressure;
  pressureRead = 33.906*voltage - 20.318;
 
  //If the pressure is below the threshold,close the valve
  //if the pressure is inside the acceptable range, open the solenoid valve
  
  if (pressureRead >= pressureThreshold && pressureRead <= pressureLimit)
  {
    digitalWrite(solenoidPin,HIGH);
    }
     else {    
    //Otherwise,close the valve
   digitalWrite(solenoidPin,LOW);
    }
//  else if(pressureRead > pressureLimit)  {
//    //Otherwise,if the pressure is above the high limit close the valve
//    digitalWrite(solenoidPin,HIGH);
//    
//  }
 
    
 Serial.print("Pressure:");
 Serial.print(pressureRead);
 Serial.println(" PSI");
 //delay(100);
  }
}
