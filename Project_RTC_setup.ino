#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal.h> // we need this library for the LCD commands
LiquidCrystal lcd(12, 11, 13, 10, 9, 8);


RTC_DS3231 rtc;

const int switchPin = 2; // switch is connected to digital pin 2
unsigned long switchOnTime; // variable to store the time the switch was turned on
unsigned long switchOffTime; // variable to store the time the switch was turned off
unsigned long switchDuration; // variable to store the time duration the switch was turned on


void setup() {
  pinMode(switchPin, INPUT);
  rtc.begin(); // start the RTC

  // Initialize serial communication for debugging
  Serial.begin(9600);

  // Initialize the RTC
  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
    
  }
  // Check if the RTC has been set before
  if (! rtc.begin()) {
    Serial.println("RTC is NOT running!");
    // Adjust the following line to set the date and time
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}
//unsigned long switchOnTime = 0;
//unsigned long switchOffTime = 0;
//unsigned long switchDuration = 0;

void loop() {
  int switchState = digitalRead(switchPin); // read the state of the switch
  if (switchState == HIGH) { // if the switch is on
    if (switchOnTime == 0) { // if this is the first time the switch has been on
      switchOnTime = millis(); // store the time the switch was turned on
    }
    if ((millis() - switchOnTime) >= 36000000) { // if the switch has been on for 10 hours (36000000 milliseconds)
      // record the time the switch has been on for 10 hours 
      // and store the data
      // signal the component
      switchOffTime = millis();
      switchOnTime = 0;
    }
  } else { // if the switch is off
    switchOffTime = millis();
    switchOnTime = 0;
  }
}


  // Check if the RTC has been set before
//  if (! rtc.begin()) {
//    Serial.println("RTC is NOT running!");
//    // Adjust the following line to set the date and time
//    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
//  }



void checkswitchstate() {
  // Read the state of the switch
  int switchState = digitalRead(switchPin);

  if (switchState == HIGH) {
    // The switch is on, check if it's the first time
    if (switchOnTime == 0) {
      switchOnTime = rtc.now().unixtime();
    }
    // Check if 10 hours have passed
    if (rtc.now().unixtime() - switchOnTime >= 36000 ) {
      switchDuration = rtc.now().unixtime() - switchOnTime;
      // Record the data and signal the component
      // Record the switch duration 
      Serial.print("switch on for : ");
      Serial.print(switchDuration);
      Serial.println(" seconds");
      switchOnTime = 0; // reset the switch on time 
    }
  } else {
    // The switch is off, reset the switch on time
    switchOnTime = 0;
  }
}
