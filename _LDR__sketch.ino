const int outputPin = 9; //Speaker connected to digital pin 9
const int ledPin = 5;  // LED connected to digital pin 13
const int sensorPin = 0; // connect sensor to analog input 0

//the next two lines set the minumum and maximum delay between blinks
const int minDuration = 1; //minimum wait between blinks
const int maxDuration = 10; //maximum wait between blinks

void setup() {
  // put your setup code here, to run once:
 pinMode(ledPin,OUTPUT); // enable output on the led pin
 Serial.begin(9600);    //initialize Serial
}

void loop() {
  // put your main code here, to run repeatedly:
  int rate = analogRead(sensorPin); //read the analog input
  // the next line scales the blink rate between the min and maximum values
  rate = map(rate,200,800,minDuration,maxDuration); // convert blink rate
  rate = constrain(rate, minDuration,maxDuration); // constrain the value

  Serial.println(rate);      //print rate to serial monitor 
  digitalWrite(ledPin,HIGH); //set the LED on
  delay(rate);               //wait duration dependent on light 
  digitalWrite(ledPin, LOW); //set the LED off
  delay(rate);
}
