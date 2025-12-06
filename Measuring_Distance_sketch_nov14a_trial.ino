/* Ping))) Sensor
 *  prints distance and changes LED flash rate
 *  depending on distance from the Ping))) sensor
 */


const int pingPin = 5;
const int ledPin = 13; //LED connected to Pin5

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(ledPin,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  int cm = ping(pingPin);
  Serial.print("The Distance is:");
  Serial.println(cm);
  digitalWrite(ledPin, HIGH); //set the LED on
  delay(cm*10);             //each centimeter adds 10 millisecond delay
  digitalWrite(ledPin,LOW);  //set the LED off
  delay(cm * 10);              //wait for two seconds
}

//returns the distance in cm
int ping(int pingPin)
{
  // estalblish variables for duration of the ping,
  // and the distance result in inches and centimeters:
  long duration, cm;

  //The PING))) is triggered by a HIGH pulse of 2 or more microseconds.
  // Give a short LOW pulse beforehand to ensure a clean HIGH pulse:
  pinMode(pingPin, OUTPUT);
  digitalWrite(pingPin,LOW);

  delayMicroseconds(2);
  digitalWrite(pingPin,HIGH);
  delayMicroseconds(5);
  digitalWrite(pingPin,LOW);

  pinMode(pingPin,INPUT);
  duration = pulseIn(pingPin,HIGH);

  //convert the time in a distance
  cm = microsecondsToCentimeters(duration);
  return cm;
}
}
