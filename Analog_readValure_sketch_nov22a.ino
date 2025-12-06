int readPin = A0;
int readVal;
float voltage = 0;
float pressureVal;
int delayTime = 500;
void setup() {
  // put your setup code here, to run once:
pinMode(readPin,INPUT);
Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  readVal = analogRead(readPin);
  //voltage = readVal;
  voltage =(5./1023.)*readVal;
  pressureVal= 33.906*voltage - 20.318;
  int pressureRead = int(pressureVal);
//   Serial.print("Voltage:");
//   Serial.print("\t");
//   Serial.print(voltage);
//   Serial.println();
  //Serial.print("AnalogRead:");
 // Serial.print("\t");
 // Serial.print(readVal);
 // Serial.println();
   Serial.print("Pressure:");
   Serial.print("\t");
   Serial.print(pressureRead);
   Serial.println();
  delay(delayTime);
}
