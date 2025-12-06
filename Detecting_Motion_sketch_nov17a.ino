/*
 * PIR sketch
 * a Passive Infrared motion sensor connected to pin 2
 * lights the LED on pin 13
 */

const int ledPin = 13;   //choose the pin for the LED
const int inputPin = 3;  // choose the input pin (for the PIR sensor)

void setup() {
  // put your setup code here, to run once:
  pinMode(ledPin, OUTPUT);   // declare LED as output
  pinMode(inputPin, INPUT);  //choose the input pin (for the PIR sensor)
}

void loop() {
  // put your main code here, to run repeatedly:
  int val = digitalRead(inputPin);  //read input value
  if (val == HIGH)                  // check if the input is HIGH
  {
    digitalWrite(ledPin, HIGH);  //turn LED on if motion detected
    delay(500);
    digitalWrite(ledPin, LOW);  //turn LED off
  }
}