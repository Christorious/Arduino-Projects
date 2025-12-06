#include <WiFi.h>
#include <WiFiServer.h>
#include <WiFiUdp.h>

#include <Wire.h>
#include <ESP8266WebServer.h>
#include "RTClib.h"
#include <Ethernet.h>
#include <ESP8266WiFi.h> // Include the library for storing data in EEPROM

const char* ssid = "ESP8266";
const char* password = "embedded-robotics";


RTC_DS3231 rtc;
unsigned long timer;

ESP8266WebServer server(80);

//Push Button Relay Control
int pbuttonPin = 9;
int relayPin = 5;
int pbuttonPin2 = 3;
int relayPin2 = 6;
int pbuttonPin3 = 4;
int relayPin3 = 8;

int val = 0;
int lightON = 0;
int pushed = 0;

int val2 = 0;
int lightON2 = 0;
int pushed2 = 0;

int val3 = 0;
int lightON3 = 0;
int pushed3 = 0;


void handleRoot() {
  String html = "<html><body>";
  html += "<h1>ESP32 Web Server</h1>";
  html += "<p>Button 1 state: <a href='/button1'>";
  html += digitalRead(pbuttonPin) == LOW ? "ON" : "OFF";
  html += "</a></p>";
  html += "<p>Button 2 state: <a href='/button2'>";
  html += digitalRead(pbuttonPin2) == LOW ? "ON" : "OFF";
  html += "</a></p>";
  html += "<p>Button 3 state: <a href='/button3'>";
  html += digitalRead(pbuttonPin3) == LOW ? "ON" : "OFF";
  html += "</a></p>";
  html += "</body></html>";
  server.send(200, "text/html", html);
}

void handleButton1() {
  digitalWrite(relayPin, digitalRead(relayPin) == LOW ? HIGH : LOW);
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void handleButton2() {
  digitalWrite(relayPin2, digitalRead(relayPin2) == LOW ? HIGH : LOW);
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void handleButton3() {
  digitalWrite(relayPin3, digitalRead(relayPin3) == LOW ? HIGH : LOW);
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

void setup() {
  // put your setup code here, to run once:
 Serial.begin(9600);
 while (!Serial) ; // wait for serial port to connect. Needed for native USB port only
 pinMode( pbuttonPin,INPUT_PULLUP);
 pinMode( relayPin,OUTPUT);
 pinMode( pbuttonPin2,INPUT_PULLUP);
 pinMode( relayPin2,OUTPUT);
 pinMode( pbuttonPin3,INPUT_PULLUP);
 pinMode( relayPin3,OUTPUT);

 if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, lets set the time!");
    // following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
//  if (! rtc.initialized()) {
//    Serial.println("RTC is NOT running!");
//    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
 

 WiFi.mode(WIFI_AP_STA);
 WiFi.softAP(ssid,password);
 Serial.print("Access Point \"");
 Serial.print(ssid);
 Serial.println("\" started");
 

 Serial.print("IP address:\t");
 Serial.println(WiFi.softAPIP());
// WiFi.begin(ssid, password);

 
  
 
 server.on("/",handleRoot);
 server.on("/button1",handleButton1);
 server.on("/button2",handleButton2);
 server.on("/button3",handleButton3);
 server.begin();
 Serial.println("Web server started ");
}

void loop() {
  server.handleClient(); 
  // put your main code here, to run repeatedly:
 val = digitalRead(pbuttonPin);
 val2 = digitalRead(pbuttonPin2);
 val3 = digitalRead(pbuttonPin3);

 //Relay1
 if (val == HIGH && lightON == LOW){
  pushed = 1 - pushed;
   if (pushed == HIGH){
    timer = millis();
   }
  delay(100);
 }
 lightON= val;

 if (pushed == HIGH && (millis() - timer >= 5000)){
  pushed = 0;
  Serial.println("Light OFF (timer)");
  digitalWrite(relayPin,LOW);
 }else if (pushed ==HIGH){
  Serial.println("Light ON");
  digitalWrite(relayPin,HIGH);   
 }else{
  Serial.println("Light OFF");
  digitalWrite(relayPin, LOW);
 }

   //Relay2  
   if (val2 == HIGH && lightON2 == LOW){
      pushed2 = 1 - pushed2;
      if (pushed2 == HIGH){
       timer = millis();
      }
      delay(100);
 }
 lightON2= val2;

 if (pushed2 == HIGH && (millis() - timer >= 30)){
  pushed2 = 0;
  Serial.println("Light OFF (timer)");
  digitalWrite(relayPin2,HIGH);
 }else if (pushed2 ==HIGH){
  Serial.println("Light ON");
  digitalWrite(relayPin2,LOW);   
 }else{
  Serial.println("Light OFF");
  digitalWrite(relayPin2, HIGH);
 } 
          //Relay3  
  if (val == HIGH && lightON == LOW){
     pushed = 1 - pushed;
     if (pushed == HIGH){
      timer = millis();
     }
    delay(100);
  }
 lightON3= val3;

 if (pushed3 == HIGH && (millis() - timer >= 30)){
  pushed3 = 0;
  Serial.println("Light OFF (timer)");
  digitalWrite(relayPin3,HIGH);
 }else if (pushed3 ==HIGH){
  Serial.println("Light ON");
  digitalWrite(relayPin3,LOW);   
 }else{
  Serial.println("Light OFF");
  digitalWrite(relayPin3, HIGH);
 }
 delay(100);  
 
 
}
    
