#include <NewPing.h>

#define TRIGGER_PIN 10
#define ECHO_PIN 11
#define MAX_DISTANCE 400

NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE); //Pin 10 is to trig& Pin 11 is to receiver while limit is 20cm
void setup() {
  // put your setup code here, to run once:
  Serial.begin (9600);
  delay(500);

}

void loop() {
  // put your main code here, to run repeatedly:
 Serial.print("The Distance is:"); // This prints the distance detected by the sonar
 Serial.println(sonar.ping_cm()); //This is prompt the sonar 
 delay(1000);   // the delay in reading from the sonar
 
}



 
