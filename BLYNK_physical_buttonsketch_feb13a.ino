// Import required libraries
#include "ESP8266WiFi.h"
#include "ESPAsyncWebServer.h"
#include "Wire.h"
#include "RTClib.h"
#include "EEPROM.h"

// Replace with your network credentials
const char* ssid = "ESP8266";
const char* password = "embedded-robotics";

RTC_DS3231 rtc;
unsigned long timer1;
unsigned long timer2;
unsigned long timer3;
bool  drainBlinkRunning = false; // Define a flag variable


//Define Status
const char* PARAM_INPUT_1 = "state";
const char* PARAM_INPUT_2 = "state2";
const char* PARAM_INPUT_3 = "state3";
 
//**********Pin Assignments***********
const int relay1 = 12; // D6 Pin of ESP8266.Pin for the Drainvalve  
const int relay2 = 13 ; // D7 Pin of ESP8266.Pin for the AirCompressor
const int relay3 = 15;  // D8 Pin of ESP8266.Solenoid valve is connected to digital pin 15 

const int switch1 = 0; // D3 Pin of ESP8266.This is the button to control the drain valve
const int switch2 = 2; // D4 Pin of ESP8266. This is the button to switch the air compressor
const int switch3 = 14;  // D5 Pin of ESP8266. This is the button to control the solenoid valve

const int RTC_SDA_PIN = 4;//D2 Pin of ESP8266. 
const int RTC_SCL_PIN = 5;// D1 Pin of ESP8266.

const int drainLED_PIN = 15; //D8 Pin of ESP8266. This led signals when the drain valve should be open after the air compressor has stopped.
const int pressureSensorPin = A0; // Pressure sensor is connected to analog pin A0
boolean solenoidState = true;   // check whether the valve is closed
//************************************

//**********Pressure Variable Declarations***********
const int numReadings = 10; // Number of readings to include in the moving average
int readings[numReadings];   //Array to hold the pressure readings
int counter = 0;              // Index of the current reading in the array
int sum = 0;               // Variable to store the sum of pressure values
float voltage;              // Variable to store the voltage
float pressureVal;            // Variable to convert pressure into PSI
int presssureRead = 0;            // Variable to store final gauge pressure
// guage pressure
int pressure ;
int  state =0;                    //state to return 1 for on or 0 for off
int Val = 0;
int old_val = 0;
 
// compressor pressure
int comPressure = 0;             //Variable to store Compressor Pressure
// stop pressure
 const int pressureStop = 60;
 
 
//*********************Variables declaration**********************
int relay_1_status = LOW; // the current status of relay1
int switch_1_status; // the current status of switch1
int last_switch_1_status = LOW; // Last status of switch1
int relay_2_status = LOW; // the current status of relay2
int switch_2_status; // the current status of switch2
int last_switch_2_status = LOW; // Last status of switch2
int relay_3_status = LOW; // the current status of relay2
int switch_3_status; // the current status of switch2
int last_switch_3_status = LOW; // Last status of switch2
//****************************************************************
 
// the following variables are unsigned longs because the time, measured in
// milliseconds, will quickly become a bigger number than can be stored in an int.
unsigned long lastDebounceTime = 0; // the last time the output pin was toggled
unsigned long debounceDelay = 50; // the debounce time; increase if the output flickers
 
// Create AsyncWebServer object on port 80
AsyncWebServer server(80);
 
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
<title>ESP8266 Web Server</title>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
html {font-family: Arial; display: inline-block; text-align: center;}
h2 {font-size: 3.0rem;}
p {font-size: 3.0rem;}
body {max-width: 600px; margin:0px auto; padding-bottom: 25px;}
.switch {position: relative; display: inline-block; width: 120px; height: 68px}
.switch input {display: none}
.slider {position: absolute; top: 0; left: 0; right: 0; bottom: 0; background-color: #F63E36; border-radius: 34px}
.slider:before {position: absolute; content: ""; height: 52px; width: 52px; left: 8px; bottom: 8px; background-color: #fff; -webkit-transition: .4s; transition: .4s; border-radius: 68px}
input:checked+.slider {background-color: #3CC33C}
input:checked+.slider:before {-webkit-transform: translateX(52px); -ms-transform: translateX(52px); transform: translateX(52px)}
</style>
</head>
<body>
<h2>ESP8266 Web Server</h2>
%BUTTONPLACEHOLDER%
%BUTTONPLACEHOLDER2%
%BUTTONPLACEHOLDER3%
<script>
function toggleCheckbox(element)
{
var xhr = new XMLHttpRequest();
if(element.checked)
{
xhr.open("GET", "/update?state=1", true);
}
else
{
xhr.open("GET", "/update?state=0", true);
}
xhr.send();
}
 
function toggleCheckbox2(element)
{
var xhr2 = new XMLHttpRequest();
if(element.checked)
{
xhr2.open("GET", "/update?state2=1", true);
}
else
{
xhr2.open("GET", "/update?state2=0", true);
}
xhr2.send();
}

function toggleCheckbox3(element)
{
var xhr3 = new XMLHttpRequest();
if(element.checked)
{
xhr3.open("GET", "/update?state3=1", true);
}
else
{
xhr3.open("GET", "/update?state3=0", true);
}
xhr3.send();
}
 
setInterval(function ( )
{
var xhttp = new XMLHttpRequest();
xhttp.onreadystatechange = function()
{
if (this.readyState == 4 && this.status == 200)
{
var inputChecked;
var outputStateM;
 
if( this.responseText == 1)
{
inputChecked = true;
outputStateM = "ON";
}
else
{
inputChecked = false;
outputStateM = "OFF";
}
document.getElementById("output").checked = inputChecked;
document.getElementById("outputState").innerHTML = outputStateM;
}
}
xhttp.open("GET", "/state", true);
xhttp.send();
 
var xhttp2 = new XMLHttpRequest();
xhttp2.onreadystatechange = function()
{
if (this.readyState == 4 && this.status == 200)
{
var inputChecked2;
var outputStateM2;
 
if( this.responseText == 1)
{
inputChecked2 = true;
outputStateM2 = "ON";
}
else
{
inputChecked2 = false;
outputStateM2 = "OFF";
}
document.getElementById("output2").checked = inputChecked2;
document.getElementById("outputState2").innerHTML = outputStateM2;
}
};
xhttp2.open("GET", "/state2", true);
xhttp2.send();

 var xhttp3 = new XMLHttpRequest();
xhttp3.onreadystatechange = function()
{
if (this.readyState == 4 && this.status == 200)
{
var inputChecked3;
var outputStateM3;
 
if( this.responseText == 1)
{
inputChecked3 = true;
outputStateM3 = "ON";
}
else
{
inputChecked3 = false;
outputStateM3 = "OFF";
}
document.getElementById("output3").checked = inputChecked3;
document.getElementById("outputState3").innerHTML = outputStateM3;
}
};
xhttp3.open("GET", "/state3", true);
xhttp3.send();
 
}, 1000 ) ;
</script>
</body>
</html>
)rawliteral";
 
// Replaces placeholder with button section in your web page
String processor(const String& var)
{
//Serial.println(var);
if(var == "BUTTONPLACEHOLDER")
{
String buttons1 ="";
String outputStateValue = outputState();
buttons1+= "<h4>Device 1 - Status <span id=\"outputState\"><span></h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"output\" " + outputStateValue + "><span class=\"slider\"></span></label>";
return buttons1;
}
 
if(var == "BUTTONPLACEHOLDER2")
{
String buttons2 ="";
String outputStateValue2 = outputState2();
buttons2+= "<h4>Device 2 - Status <span id=\"outputState2\"><span></h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox2(this)\" id=\"output2\" " + outputStateValue2 + "><span class=\"slider\"></span></label>";
return buttons2;
}


if(var == "BUTTONPLACEHOLDER3")
{
String buttons3 ="";
String outputStateValue3 = outputState3();
buttons3+= "<h4>Device 3 - Status <span id=\"outputState3\"><span></h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox3(this)\" id=\"output3\" " + outputStateValue3 + "><span class=\"slider\"></span></label>";
return buttons3;
}
return String();
}
 
String outputState()
{
if(digitalRead(relay1))
{
return "checked";
}
else
{
return "";
}
return "";
}
String outputState2()
{
if(digitalRead(relay2))
{
return "checked";
}
else
{
return "";
}
return "";
}

String outputState3()
{
if(digitalRead(relay3))
{
return "checked";
}
else
{
return "";
}
return "";
}
 
void setup()
{
// Serial port for debugging purposes
Serial.begin(115200);

 pinMode(pressureSensorPin, INPUT);// set up pins for PressureSensorPin
 
pinMode(relay1, OUTPUT);
digitalWrite(relay1, LOW);
pinMode(switch1, INPUT_PULLUP);
 
pinMode(relay2, OUTPUT);
digitalWrite(relay2, LOW);
pinMode(switch2, INPUT_PULLUP);

pinMode(relay3, OUTPUT);
digitalWrite(relay3, LOW);
pinMode(switch3, INPUT_PULLUP);

pinMode(drainLED_PIN,OUTPUT);

 if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
 rtc.begin();
 Wire.begin(RTC_SDA_PIN, RTC_SCL_PIN);
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, lets set the time!");
    // following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

    // Read the last stored time from EEPROM
  int hour = EEPROM.read(0);
  int minute = EEPROM.read(1);
  int second = EEPROM.read(2);
  // DateTime lastTime = rtc.now();
  DateTime lastTime = DateTime(0, 0, 0, hour, minute, second);
  
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.print("Access Point \"");
  Serial.print(ssid);
  Serial.println("\" started");
  Serial.print("IP address:\t");
  Serial.println(WiFi.softAPIP());
 
// Route for root / web page
server.on("/", HTTP_GET, [](AsyncWebServerRequest *request)
{
request->send_P(200, "text/html", index_html, processor);
});
 
// Send a GET request
server.on("/update", HTTP_GET, [] (AsyncWebServerRequest *request)
{
String inputMessage;
String inputParam;
 
// GET input1 value on <ESP_IP>/update?state=<inputMessage>
if (request->hasParam(PARAM_INPUT_1))
{
inputMessage = request->getParam(PARAM_INPUT_1)->value();
inputParam = PARAM_INPUT_1;
digitalWrite(relay1, inputMessage.toInt());
relay_1_status = !relay_1_status;
}
else
{
inputMessage = "No message sent";
inputParam = "none";
}
Serial.println(inputMessage);
request->send(200, "text/plain", "OK");
 
String inputMessage2;
String inputParam2;
 
if (request->hasParam(PARAM_INPUT_2))
{
inputMessage2 = request->getParam(PARAM_INPUT_2)->value();
inputParam2 = PARAM_INPUT_2;
digitalWrite(relay2, inputMessage2.toInt());
relay_2_status = !relay_2_status;
}
else
{
inputMessage2 = "No message sent";
inputParam2 = "none";
}
Serial.println(inputMessage2);
request->send(200, "text/plain", "OK");


String inputMessage3;
String inputParam3;
 
if (request->hasParam(PARAM_INPUT_3))
{
inputMessage3 = request->getParam(PARAM_INPUT_3)->value();
inputParam3 = PARAM_INPUT_3;
digitalWrite(relay3, inputMessage3.toInt());
relay_3_status = !relay_3_status;
}
else
{
inputMessage3 = "No message sent";
inputParam3 = "none";
}
Serial.println(inputMessage3);
request->send(200, "text/plain", "OK");
});
 
// Send a GET request to <ESP_IP>/state
server.on("/state", HTTP_GET, [] (AsyncWebServerRequest *request)
{
request->send(200, "text/plain", String(digitalRead(relay1)).c_str());
});
 
server.on("/state2", HTTP_GET, [] (AsyncWebServerRequest *request)
{
request->send(200, "text/plain", String(digitalRead(relay2)).c_str());
});

server.on("/state3", HTTP_GET, [] (AsyncWebServerRequest *request)
{
request->send(200, "text/plain", String(digitalRead(relay3)).c_str());
});
// Start server
server.begin();
}
 
void loop()
{
  //Check if the drainBlink function is running
  if(!drainBlinkRunning){
  checkTimer(); 
  
  }
 
   
  
  DateTime now = rtc.now();

  // Store the current time in EEPROM every minute
  if (now.second() == 0) {
    EEPROM.write(0, now.hour());
    EEPROM.write(1, now.minute());
    EEPROM.write(2, now.second());
   // Commit the data to the EEPROM
    EEPROM.commit();
  }

  
  // checks the time of the day in hours and minutes,if the relay is still on at that time turns it off  after 1 minute
  if (now.hour() == 8 && now.minute() == 0) {
    int reading1;
   switch_1_status = reading1;
    timer1 = millis();
  }
  if (now.hour() == 14 && now.minute() == 0) {
    int reading2;
    switch_2_status = reading2;
    timer2 = millis();
  }
  if (now.hour() == 16 && now.minute() == 0) {
    int reading3;
    switch_3_status = reading3;
    timer3 = millis();
  }
  
   int reading1 = digitalRead(switch1);
   if (reading1 != last_switch_1_status){   // Meaning if the reading1 is not LOW but HIGH
    lastDebounceTime = millis(); // reset the debouncing timer
   }
 
   if ((millis() - lastDebounceTime) > debounceDelay) { //If the  difference between the time recorde and the lastDebounceTime is greater than the debounce Delay
     if (reading1 != switch_1_status){ //then check if the switch1 status is HIGH or equal to reading1
       switch_1_status = reading1;   // if not, then reading1 should be equal to switch_1_status 

       if (switch_1_status == LOW && relay_2_status ==LOW){ // if switch1 is equal to HIGH then
        relay_1_status = !relay_1_status; // the relay status should be HIGH and not LOW
       //This means that you can't control switch 2 on whiles button 1 is active
        digitalWrite(switch2,LOW);
        // switch_2_status ==  HIGH; // Turn off switch 2 if switch 1 is turned on
         }
//         else if ( switch_1_status == LOW){
//          relay_1_status == !relay_1_status;
//         }
       }
    }
 
    int reading2 = digitalRead(switch2);
    if (reading2 != last_switch_2_status){
      lastDebounceTime = millis();
    }
 
    if ((millis() - lastDebounceTime) > debounceDelay){
      if (reading2 != switch_2_status){
         switch_2_status = reading2;
         if (switch_2_status == LOW && relay_1_status == LOW){
             relay_2_status = !relay_2_status;
           //This means that you can't switch relay 1 on whiles button 2 is active  
           digitalWrite(switch1,LOW);  // Turn off switch 1 if switch 2 is turned on    
            //switch_1_status == LOW ;             
           }
         }
      }


      int reading3 = digitalRead(switch3);
      if (reading3 != last_switch_3_status){
        lastDebounceTime = millis();
      }
 
      if ((millis() - lastDebounceTime) > debounceDelay){
        if (reading3 != switch_3_status){
           switch_3_status = reading3;
           if (switch_3_status == LOW && relay_1_status ==LOW){
             relay_3_status = !relay_3_status;
             pressureCal();
           }
         }
       }
// set the LED:
digitalWrite(relay1, relay_1_status);
digitalWrite(relay2, relay_2_status);
digitalWrite(relay3, relay_3_status);
 
// save the reading. Next time through the loop, it'll be the lastButtonState:
last_switch_1_status = reading1;
last_switch_2_status = reading2;
last_switch_3_status = reading3;


}

void checkTimer() {
  if (millis() - timer1 >= 120000 ) {
    //Turn off relay1
    digitalWrite(relay1, LOW);
    relay_1_status = LOW;
    timer1 = 0;
  }
  if (millis() - timer2 >= 240000) {
    //Turn off relay2
    digitalWrite(relay2, LOW);
    relay_2_status = LOW;
    timer2 = 0;
   drainBlink();
   drainBlinkRunning = false;
   
    //until the valve is finished, you can't activate the button 1
     //digitalWrite(switch1,HIGH);
     //delay(300000); //Let the valve open for 2 minutes which is 300000 milliseconds
    // switch_1_status = HIGH; // Turn ON switch 1 after switch 2 is turned off   
  }
  
  if (millis() - timer2 >= 242000) {
    digitalWrite(switch1, HIGH);
     delay(3000); //Let the drain valve open for 0.5 minutes 
    //switch_1_status = HIGH;
    drainBlinkRunning = true; 
    //Restart();
  }
  
   
 //last_switch_1_status = reading1;
  if (millis() - timer3 >= 60000) {
    digitalWrite(relay3, LOW);
    relay_3_status = LOW;
    timer3 = 0;
  }
}


void drainBlink(){
  //Set flag to true
  //drainBlinkRunning = true;
  
    // Check if button2 is off
  if (switch_2_status == HIGH) {
    // Wait for 30 milliseconds
    delay(30);
    // Blink the LED 150 times
    for (int i = 0; i < 150; i++) {
      digitalWrite(drainLED_PIN, HIGH);
      delay(100);
      digitalWrite(drainLED_PIN, LOW);
      delay(100);
      }
     }
    
    //Restart();
   
   //Set flag to false
   // drainBlinkRunning = false;
   }
   
   

 void Restart(){
  //this is to write about how the system should restart after the  first loop is carried out
  // Restore switch status and timer values to default
    int reading1;
    int reading2;
    int reading3;
    last_switch_1_status = reading1;
    last_switch_2_status = reading2;
    last_switch_3_status = reading3;
    timer1 =0;
    timer2 =0;
    timer3 =0;
 }

 void pressureCal() {
   // read from analog pin for the pressure sensor value
  int pressure = analogRead(pressureSensorPin);

// convert analog reading to pressure
  float voltage = (5.0/1023.0)*pressure;                     //Convert the pressure reading to a voltage value

 // Convert the voltage to a pressure reading in PSI
  float pressureVal = 33.906 * voltage - 20.318;
  int pressureRead = int(pressureVal);

   // Add the pressure reading to the array
  readings[counter] = pressureRead;

  // Increment the index
  counter++;

  // Reset the index to 0 if it reaches the end of the array
  if(counter >= numReadings){
    counter = 0;
  }

  // Initialize the sum of the readings to 0
  sum = 0;

  // Iterate through the readings array
  for (int i = 0; i < numReadings; i++) {
    // Add the pressure reading to the sum
    sum += readings[i];
  }

  // Calculate the average pressure
  int avgPressure = sum / numReadings;

comPressure = avgPressure  ;    // Calculate the compressor pressure

if (pressureRead < pressureStop){
  Val = LOW;
   solenoidState = false;
}else if(comPressure == pressureStop) {
   Val = LOW; 
}else {
   Val = HIGH;
}

 

//check if there is a transition
if ((Val ==HIGH)&& (old_val== LOW)){
  //comPressure = pressureRead - comPressure;
  solenoidState = true;
  //delay(1000); 
  
}
 //delay(10000);
old_val = Val;
//pressureRead = avgPressure; //val is now old,let's store it

if (solenoidState== true){
  digitalWrite(relay3,HIGH); // turn the solenoid ON
  delay (7000);
}else {
  digitalWrite(relay3,LOW);
}
 }
