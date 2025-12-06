// Name pin 10 as motorPin for motor pin identification
int motorPin1 = 3;
int motorPin2 = 4;
// Name pin A0 as potPin for potentiometer pin identification
int potPin = A0;

int rotDirection = 0;
int controlValue = 0;

void setup () {
  pinMode(potPin, INPUT); 
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
}

void loop() {
  controlValue = analogRead(potPin);
//  analogWrite(motorPin1, controlValue/4);
//  analogWrite(motorPin2, 4/controlValue);
  

  // If button is pressed - change rotation direction
  if (controlValue== 200  & rotDirection == 0) {
    digitalWrite(motorPin1, HIGH);
    digitalWrite(motorPin2, LOW);
    rotDirection = 1;
    delay(20);
   
  }
  // If button is pressed - change rotation direction
  if (controlValue == 700 & rotDirection == 1) {
    digitalWrite(motorPin1, LOW);
    digitalWrite(motorPin2, HIGH);
    rotDirection = 0;
    delay(20);
    
  }
  // wait 2 milliseconds ADC to settle after the last reading:
  delayMicroseconds(2);
}
