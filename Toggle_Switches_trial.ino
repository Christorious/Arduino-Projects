const int relay1 = 12; // D6 Pin of ESP8266.Pin for the Drainvalve  
const int relay2 = 13 ; // D7 Pin of ESP8266.Pin for the AirCompressor
const int relay3 = 15;  // D8 Pin of ESP8266.Solenoid valve is connected to digital pin 15 

const int switch1 = 0; // D3 Pin of ESP8266.This is the button to control the drain valve
const int switch2 = 2; // D4 Pin of ESP8266. This is the button to switch the air compressor
const int switch3 = 14;  // D5 Pin of ESP8266. This is the button to control the solenoid valve

//const int RTC_SDA_PIN = 4;//D2 Pin of ESP8266. Co
//const int RTC_SCL_PIN = 5;// D1 Pin of ESP8266.

int reading1;
int reading2;
int reading3;

//*********************Variables declaration**********************
int relay_1_status = LOW; // the current status of relay1
int switch_1_status; // the current status of switch1
int last_switch_1_status = HIGH; // Last status of switch1
int relay_2_status = LOW; // the current status of relay2
int switch_2_status; // the current status of switch2
int last_switch_2_status = HIGH; // Last status of switch2
int relay_3_status = LOW; // the current status of relay2
int switch_3_status; // the current status of switch2
int last_switch_3_status = HIGH; // Last status of switch2
//****************************************************************

unsigned long lastDebounceTime = 0; // the last time the output pin was toggled
unsigned long debounceDelay = 10; // the debounce time; increase if the output flickers

bool anyButtonPressed = false; // Initialize with false

 void setup()
{
// Serial port for debugging purposes
Serial.begin(9600);
 
pinMode(relay1, OUTPUT);
digitalWrite(relay1, LOW);
pinMode(switch1, INPUT_PULLUP);
 
pinMode(relay2, OUTPUT);
digitalWrite(relay2, LOW);
pinMode(switch2, INPUT_PULLUP);

pinMode(relay3, OUTPUT);
digitalWrite(relay3, LOW);
pinMode(switch3, INPUT);

}

void loop()
{

  int reading1 = digitalRead(switch1);
if (reading1 != last_switch_1_status) {
  lastDebounceTime = millis(); // reset the debouncing timer
}

if ((millis() - lastDebounceTime) > debounceDelay) {
  if (reading1 != switch_1_status) {
    switch_1_status = reading1;
    if (switch_1_status == LOW && relay_2_status ==LOW ) {
      relay_1_status = !relay_1_status; 
      switch_2_status= HIGH; // Turn off switch 2 if switch 1 is turned on
      Serial.println(switch_1_status);
      
    }else if(relay_2_status ==LOW && switch_1_status == LOW ){
      relay_1_status =!relay_1_status;
    }
  }
}

int reading2 = digitalRead(switch2);
if (reading2 != last_switch_2_status) {
  lastDebounceTime = millis();
}

if ((millis() - lastDebounceTime) > debounceDelay) {
  if (reading2 != switch_2_status) {
    switch_2_status = reading2;
       
    if (switch_2_status == LOW && relay_1_status == LOW ) { // Check if switch 2 is on and switch 1 is off
      relay_2_status = !relay_2_status;   
     // switch_1_status = HIGH;
       Serial.println(switch_2_status);
    }
//  }else if (relay_2_status == LOW) {
//      relay_1_status = !relay_1_status;
//   
  }
}

int reading3 = digitalRead(switch3);
if (reading3 != last_switch_3_status) {
  lastDebounceTime = millis();
}

if ((millis() - lastDebounceTime) > debounceDelay) {
  if (reading3 != switch_3_status) {
    switch_3_status = reading3;
    if (switch_3_status == HIGH) {
      relay_3_status = !relay_3_status;
    }
  }
}

//int reading1 = digitalRead(switch1);
//int reading2 = digitalRead(switch2);
// if (reading1== LOW){
//  digitalWrite(relay1,!relay_1_status);
//  delay(100);
// }else{
// digitalWrite(relay1,relay_1_status);
//  delay(100);
// }
// if(reading2==HIGH){
//  digitalWrite(relay2,!relay_2_status);
//  delay(100);
// }else{
//  digitalWrite(relay2,relay_2_status);
//  delay(100);
// }
// set the LED:
digitalWrite(relay1, relay_1_status);
digitalWrite(relay2, relay_2_status);
digitalWrite(relay3, relay_3_status);
 
// save the reading. Next time through the loop, it'll be the lastButtonState:
last_switch_1_status = reading1;
last_switch_2_status = reading2;
last_switch_3_status = reading3;


}

 void ButtonAction(){
  
  }
