int readPin = A0;
int readVal;
int delayTime = 500;
void setup() {
  // put your setup code here, to run once:
pinMode(readPin,INPUT);
Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  readVal = analogRead(readPin);
   Serial.print("AnalogRead:");
   Serial.print("\t");
   Serial.print(readVal);
   Serial.println();
  delay(delayTime);
}
