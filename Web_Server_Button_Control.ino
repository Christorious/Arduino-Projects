#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include "RTClib.h"
#include <Wire.h>

const char* ssid = "ESP8266";
const char* password = "embedded-robotics";

//Specifying the Webserver instance to connect with HTTP Port: 80
ESP8266WebServer server(80);

RTC_DS3231 rtc;
unsigned long timer;

 // function prototypes for HTTP handlers
// void handleRoot();
// void handleButton1();
// void handleButton2();
// void handleButton3();

//Push Button Relay Control
int pbuttonPin = 0; //D3
int relayPin = 14;  //D5
int pbuttonPin2 = 12; //D6
int relayPin2 = 2;    //D4
int pbuttonPin3 = 15;  //D8
int relayPin3 = 13;    //D7

int val = 0;
int lightON = 0;
int pushed = 0;

int val2 = 0;
int lightON2 = 0;
int pushed2 = 0;

int val3 = 0;
int lightON3 = 0;
int pushed3 = 0;

void setup() {
  //Start the serial communication channel
  Serial.begin(115200);
  Serial.println();

 pinMode( pbuttonPin,INPUT_PULLUP);
 pinMode( relayPin,OUTPUT);
 pinMode( pbuttonPin2,INPUT_PULLUP);
 pinMode( relayPin2,OUTPUT);
 pinMode( pbuttonPin3,INPUT_PULLUP);
 pinMode( relayPin3,OUTPUT);

//Setting the AP Mode with SSID, Password, and Max Connection Limit
  if(WiFi.softAP(ssid,password,1)==true)
  {
    Serial.print("Access Point is Created with SSID: ");
    Serial.println(ssid);
    Serial.print("Access Point IP: ");
    Serial.println(WiFi.softAPIP());
  }
  else
  {
    Serial.println("Unable to Create Access Point");
  }

//Specifying the functions which will be executed upon corresponding GET request from the client
 server.on("/",handleRoot);
 server.on("/button1",handleButton1);
 server.on("/button2",handleButton2);
 server.on("/button3",handleButton3);

//Starting the Server
  server.begin();
  Serial.println("Web Server Started");

  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }

  if (rtc.lostPower()) {
    Serial.println("RTC lost power, lets set the time!");
    // following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
 
}


void loop() {
  //Assign the server to handle the clients
  server.handleClient();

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
