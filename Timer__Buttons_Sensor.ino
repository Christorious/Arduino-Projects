#include "ESPAsyncWebServer.h"
#include "Wire.h"
#include "RTClib.h"

// Replace with your network credentials
const char* ssid = "ESP8266";
const char* password = "embedded-robotics";

// Define RTC object
RTC_DS3231 rtc;

// Define relay pins
const int relay1 = 12; // D6 Pin of ESP8266.
const int relay2 = 13; // D7 Pin of ESP8266.
const int relay3 = 14; // D5 Pin of ESP8266.

// Define switch pins
const int switch1 = 0; // D3 Pin of ESP8266.
const int switch2 = 2; // D4 Pin of ESP8266.
const int switch3 = 15; // D8 Pin of ESP8266.

// Define status
const char* PARAM_INPUT_1 = "state";
const char* PARAM_INPUT_2 = "state2";
const char* PARAM_INPUT_3 = "state3";

// Declare status variables
int relay1_status = LOW;
int switch1_status;
int last_switch1_status = LOW;
int relay2_status = LOW;
int switch2_status;
int last_switch2_status = LOW;
int relay3_status = LOW;
int switch3_status;
int last_switch3_status = LOW;

// Debounce time; increase if the output flickers
unsigned long debounce_delay = 50;
unsigned long last_debounce_time1 = 0;
unsigned long last_debounce_time2 = 0;
unsigned long last_debounce_time3 = 0;

// Define timer values for time-based actions
unsigned long timer1 = 0;
unsigned long timer2 = 0;
unsigned long timer3 = 0;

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
    input:checked+.slider:before {-webkit-transform: translateX(52px); -ms-transform: translateX(52px); transform: translateX(52px);}
.slider.round {border-radius: 34px;}
.slider.round:before {border-radius: 68px;}
</style>

</head>
<body>
  <h2>ESP8266 Web Server</h2>
  <p>Relay 1: <strong>@@RELAY1_STATE@@</strong></p>
  <label class="switch">
    <input type="checkbox" onchange="toggleRelay1(this)" @@RELAY1_CHECKED@@>
    <div class="slider round"></div>
  </label>
  <p>Relay 2: <strong>@@RELAY2_STATE@@</strong></p>
  <label class="switch">
    <input type="checkbox" onchange="toggleRelay2(this)" @@RELAY2_CHECKED@@>
    <div class="slider round"></div>
  </label>
  <p>Relay 3: <strong>@@RELAY3_STATE@@</strong></p>
  <label class="switch">
    <input type="checkbox" onchange="toggleRelay3(this)" @@RELAY3_CHECKED@@>
    <div class="slider round"></div>
  </label>
  <script>
    function toggleRelay1(element) {
      let state = element.checked ? 1 : 0;
      console.log(`State: ${state}`);
      fetch(`/?state=${state}`);
    }
    
    function toggleRelay2(element) {
      let state = element.checked ? 1 : 0;
      console.log(`State: ${state}`);
      fetch(`/?state2=${state}`);
    }
    
    function toggleRelay3(element) {
      let state = element.checked ? 1 : 0;
      console.log(`State: ${state}`);
      fetch(`/?state3=${state}`);
    }
    
    setInterval(function() {
      fetch('/status')
        .then(function(response) {
          return response.json();
        })
        .then(function(data) {
          console.log(data);
          document.querySelector('#relay1').innerHTML = data.relay1_status;
          document.querySelector('#relay2').innerHTML = data.relay2_status;
          document.querySelector('#relay3').innerHTML = data.relay3_status;
          document.querySelector('input[type="checkbox"][name="state"]').checked = data.relay1_status == "HIGH";
          document.querySelector('input[type="checkbox"][name="state2"]').checked = data.relay2_status == "HIGH";
          document.querySelector('input[type="checkbox"][name="state3"]').checked = data.relay3_status == "HIGH";
        });
    }, 1000);
    
  </script>
</body>
</html>
)rawliteral";
void setup() {
 // Serial port for debugging purposes
Serial.begin(115200);
// Set relay pins as output
pinMode(relay1, OUTPUT);
pinMode(relay2, OUTPUT);
pinMode(relay3, OUTPUT);
// Set switch pins as input with internal pullup resistor
pinMode(switch1, INPUT_PULLUP);
pinMode(switch2, INPUT_PULLUP);
pinMode(switch3, INPUT_PULLUP);
// Initialize RTC
Wire.begin();
rtc.begin();
// Set RTC time (uncomment and modify to set the time)
 rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
// Connect to Wi-Fi network
WiFi.mode(WIFI_AP_STA);
WiFi.softAP(ssid,password);
WiFi.begin(ssid, password);
while (WiFi.status() != WL_CONNECTED) {
delay(1000);
Serial.println("Openning the WiFi Access Point...");
Serial.print("Access Point \"");
Serial.print (ssid);
}
Serial.println("Connected to WiFi");
// Print ESP8266 Local IP Address
Serial.println(WiFi.localIP());
// Define HTTP routes
server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
request->send_P(200, "text/html", index_html);
});
server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request){
String json = "{";
json += "\"relay1\":"; json += relay1_status == HIGH ? "true" : "false";
json += ",\"relay2\":"; json += relay2_status == HIGH ? "true" : "false";
json += ",\"relay3\":"; json += relay3_status == HIGH ? "true" : "false";
json += "}";
request->send(200, "application/json", json);
});
server.on("/state", HTTP_GET, [](AsyncWebServerRequest *request){
int state = request->getParam(PARAM_INPUT_1)->value().toInt();
digitalWrite(relay1, state);
relay1_status = state;
request->send(200, "text/plain", "OK");
});
server.on("/state2", HTTP_GET, [](AsyncWebServerRequest *request){
int state = request->getParam(PARAM_INPUT_2)->value().toInt();
digitalWrite(relay2, state);
relay2_status = state;
request->send(200, "text/plain", "OK");
});
server.on("/state3", HTTP_GET, [](AsyncWebServerRequest *request){
int state = request->getParam(PARAM_INPUT_3)->value().toInt();
digitalWrite(relay3, state);
relay3_status = state;
request->send(200, "text/plain", "OK");
});
// Start server
server. begin();
}



void loop() {
  checkTimer();
  DateTime now = rtc.now();
  
  if (now.hour() == 8 && now.minute() == 0) {
    digitalWrite(relay1, HIGH);
    relay1_status = HIGH;
    timer1 = millis();
  }
  if (now.hour() == 12 && now.minute() == 0) {
    digitalWrite(relay2, HIGH);
    relay2_status = HIGH;
    timer2 = millis();
  }
  if (now.hour() == 16 && now.minute() == 0) {
    digitalWrite(relay3, HIGH);
    relay3_status = HIGH;
    timer3 = millis();
  }
  
  switch1_status = digitalRead(switch1);
  if (switch1_status != last_switch1_status) {
    last_debounce_time1 = millis();
  }
  if (millis() - last_debounce_time1 > debounce_delay) {
    if (switch1_status != switch1_status) {
      switch1_status = switch1_status;
      if (switch1_status == HIGH) {
        relay1_status = !relay1_status;
        digitalWrite(relay1, relay1_status);
      }
    }
  }
  last_switch1_status = switch1_status;
  
  switch2_status = digitalRead(switch2);
if (switch2_status != last_switch2_status) {
last_debounce_time2 = millis();
}
if (millis() - last_debounce_time2 > debounce_delay) {
if (switch2_status != last_switch2_status) {
last_switch2_status = switch2_status;
if (switch2_status == HIGH) {
relay2_status = !relay2_status;
digitalWrite(relay2, relay2_status);
      }
    }
  }
 last_switch2_status = switch2_status;
  
  switch3_status = digitalRead(switch3);
if (switch3_status != last_switch3_status) {
last_debounce_time3 = millis();
}
if (millis() - last_debounce_time3 > debounce_delay) {
if (switch3_status != last_switch3_status) {
last_switch3_status = switch3_status;
if (switch3_status == HIGH) {
relay3_status = !relay3_status;
digitalWrite(relay3, relay3_status);
      }
    }
  }
  last_switch3_status = switch3_status; 
}
void handleStatus(AsyncWebServerRequest *request){
  String relay1State = (relay1_status == HIGH) ? "ON" : "OFF";
  String relay2State = (relay2_status == HIGH) ? "ON" : "OFF";
  String relay3State = (relay3_status == HIGH) ? "ON" : "OFF";
  String switch1State = (switch1_status == HIGH) ? "ON" : "OFF";
  String switch2State = (switch2_status == HIGH) ? "ON" : "OFF";
  String switch3State = (switch3_status == HIGH) ? "ON" : "OFF";
  
  String json = "{";
  json += "\"relay1\":\"" + relay1State + "\",";
  json += "\"relay2\":\"" + relay2State + "\",";
  json += "\"relay3\":\"" + relay3State + "\",";
  json += "\"switch1\":\"" + switch1State + "\",";
  json += "\"switch2\":\"" + switch2State + "\",";
  json += "\"switch3\":\"" + switch3State + "\"";
  json += "}";
  
  request->send(200, "application/json", json);
}

void checkTimer() {
  if (millis() - timer1 >= 60000) {
    digitalWrite(relay1, LOW);
    relay1_status = LOW;
    timer1 = 0;
  }
  if (millis() - timer2 >= 60000) {
    digitalWrite(relay2, LOW);
    relay2_status = LOW;
    timer2 = 0;
  }
  if (millis() - timer3 >= 60000) {
    digitalWrite(relay3, LOW);
    relay3_status = LOW;
    timer3 = 0;
  }
}
