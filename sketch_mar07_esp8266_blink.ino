int led = 13;
int pushButton = 2;

void setup() {
  pinMode(led, OUTPUT);       // pin 2 is an output pin
  pinMode(pushButton, INPUT_PULLUP); // pin 5 is an input --the button
}

void loop() {
  int pushButtonState;

  pushButtonState = digitalRead(pushButton);
  if (pushButtonState == LOW) {
    //we pushed the button
    digitalWrite(led, HIGH); //so turn on the LED
  }
  else // button not pressed
  {
    digitalWrite(led, LOW);
  }

}
