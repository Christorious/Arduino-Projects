// Import required libraries
#ifdef ESP32
  #include <WiFi.h>
  #include <AsyncTCP.h>
#else
  #include <ESP8266WiFi.h>
  #include <ESPAsyncTCP.h>
#endif
#include <ESPAsyncWebServer.h>

// Replace with your network credentials
const char*  ssid = "ESP8266";
const char* password = "embedded-robotics";


const char* PARAM_INPUT_1 = "state1";
const char* PARAM_INPUT_2 = "state2";
const char* PARAM_INPUT_3 = "state3";

const int output1 = 14;  //D5
const int output2 = 12;  //D6
const int output3 = 13;  //D7
const int buttonPin1 = 0;  //D3
const int buttonPin2 = 2;  //D4
const int buttonPin3 = 15;  //D8

// Variables will change:
int ledState1 = LOW;          // the current state of the output pin 1
int ledState2 = LOW;          // the current state of the output pin 2
int ledState3 = LOW;          // the current state of the output pin 3

int buttonState1;             // the current reading from the input pin 1
int buttonState2;             // the current reading from the input pin 2
int buttonState3;             // the current reading from the input pin 3

int lastButtonState1 = LOW;   // the previous reading from the input pin 1
int lastButtonState2 = LOW;   // the previous reading from the input pin 2
int lastButtonState3 = LOW;   // the previous reading from the input pin 3

// the following variables are unsigned longs because the time, measured in
// milliseconds, will quickly become a bigger number than can be stored in an int.
unsigned long lastDebounceTime1 = 0;  // the last time the output pin 1 was toggled
unsigned long lastDebounceTime2 = 0;  // the last time the output pin 2 was toggled
unsigned long lastDebounceTime3 = 0;  // the last time the output pin 3 was toggled

unsigned long debounceDelay = 50;    // the debounce time; increase if the output flickers

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>ESP Web Server</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    html {font-family: Arial; display: inline-block; text-align: center;}
    h2 {font-size: 3.0rem;}
    p {font-size: 3.0rem;}
    body {max-width: 600px; margin:0px auto; padding-bottom: 25px;}
    .switch {position: relative; display: inline-block; width: 120px; height: 68px} 
    .switch input {display: none}
    .slider {position: absolute; top: 0; left: 0; right: 0; bottom: 0; background-color: #ccc; border-radius: 34px}
    .slider:before {position: absolute; content: ""; height: 52px; width: 52px; left: 8px; bottom: 8px; background-color: #fff; -webkit-transition: .4s; transition: .4s; border-radius: 68px}
    input:checked+.slider {background-color: #2196F3}
    input:checked+.slider:before {-webkit-transform: translateX(52px); -ms-transform: translateX(52px); transform: translateX(52px)}
  </style>
</head>
<body>
  <h2>ESP Web Server</h2>
  <h4>Output 1 - GPIO 2 - State <span id="outputState1"></span></h4>
  <label class="switch">
    <input type="checkbox" onchange="toggleCheckbox(this)" id="output1">
    <span class="slider"></span>
  </label>
  <br><br>
  <h4>Output 2 - GPIO 3 - State <span id="outputState2"></span></h4>
  <label class="switch">
    <input type="checkbox" onchange="toggleCheckbox(this)" id="output2">
    <span class="slider"></span>
  </label>
  <br><br>
  <h4>Output 3 - GPIO 4 - State <span id="outputState3"></span></h4>
  <label class="switch">
    <input type="checkbox" onchange="toggleCheckbox(this)" id="output3">
    <span class="slider"></span>
  </label>
<script>
function toggleCheckbox(element) {
  var xhr = new XMLHttpRequest();
  if(element.checked){ xhr.open("GET", "/update?state=" + element.id.slice(-1) + "&value=1", true); }
  else { xhr.open("GET", "/update?state=" + element.id.slice(-1) + "&value=0", true); }
  xhr.send();
}

setInterval(function () {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var states = this.responseText.split(",");
      document.getElementById("outputState1").innerHTML = states[0];
      document.getElementById("outputState2").innerHTML = states[1];
      document.getElementById("outputState3").innerHTML = states[2];
      document.getElementById("output1").checked = states[0] == "1";
      document.getElementById("output2").checked = states[1] == "1";
      document.getElementById("output3").checked = states[2] == "1";
    }
  };
  xhttp.open("GET", "/getstate", true);
  xhttp.send();
}, 1000);
</script>
</body>
</html>)rawliteral";
String processor(const String& var){
  Serial.println(var);
  if(var == "BUTTONPLACEHOLDER"){
    String buttons ="";
    buttons += "<h4>Output 1 - GPIO 2 - State <span id='outputState1'></span></h4>";
    buttons += "<label class='switch'>";
    buttons += "<input type='checkbox' id='output1' onchange='toggleCheckbox(this, 1)'>";
    buttons += "<span class='slider'></span>";
    buttons += "</label>";
    buttons += "<br><br>";
    buttons += "<h4>Output 2 - GPIO 3 - State <span id='outputState2'></span></h4>";
    buttons += "<label class='switch'>";
    buttons += "<input type='checkbox' id='output2' onchange='toggleCheckbox(this, 2)'>"; 
    buttons += "<span class='slider'></span>";
    buttons += "</label>";
    buttons += "<br><br>";
    buttons += "<h4>Output 3 - GPIO 4 - State <span id='outputState3'></span></h4>";
    buttons += "<label class='switch'>";
    buttons += "<input type='checkbox' id='output3' onchange='toggleCheckbox(this, 3)'>"; 
    buttons += "<span class='slider'></span>";
    buttons += "</label>";
    }
    return buttons;
  }
  return String();
}

String outputState1(){
  if(digitalRead(GPIO2)){
    return "checked";
  }
  else {
    return "";
  }
  return "";
}

String outputState2(){
  if(digitalRead(GPIO3)){
    return "checked";
  }
  else {
    return "";
  }
  return "";
}

String outputState3(){
  if(digitalRead(GPIO4)){
    return "checked";
  }
  else {
    return "";
  }
  return "";
}

void setup (){
  // Serial port for debugging purposes
  Serial.begin(115200);
  
pinMode(output1, OUTPUT);
pinMode(output2, OUTPUT);
pinMode(output3, OUTPUT);

 digitalWrite(output1, LOW);
 digitalWrite(output2, LOW);
 digitalWrite(output3, LOW);
 
pinMode(buttonPin1, INPUT_PULLUP);
pinMode(buttonPin2, INPUT_PULLUP);
pinMode(buttonPin3, INPUT_PULLUP);

// Send a GET request to <ESP_IP>/update?state=<inputMessage>
  server.on("/update", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage1;
    String inputParam1;
    // GET input1 value on <ESP_IP>/update?state=<inputMessage>
    if (request->hasParam(PARAM_INPUT_1)) {
      inputMessage1 = request->getParam(PARAM_INPUT_1)->value();
      inputParam1 = PARAM_INPUT_1;
      digitalWrite(output, inputMessage.toInt());
      ledState1 = !ledState1;
    }
    else {
      inputMessage1 = "No message sent";
      inputParam1 = "none";
    }
    Serial.println(inputMessage1);
    request->send(200, "text/plain", "OK");
  });

  // Send a GET request to <ESP_IP>/update?state=<inputMessage>
  server.on("/update", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage2;
    String inputParam2;
    // GET input1 value on <ESP_IP>/update?state=<inputMessage>
    if (request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_2)->value();
      inputParam2 = PARAM_INPUT_2;
      digitalWrite(output2, inputMessage.toInt());
      ledState2 = !ledState2;
    }
    else {
      inputMessage2 = "No message sent";
      inputParam2 = "none";
    }
    Serial.println(inputMessage2);
    request->send(200, "text/plain", "OK");
  });

  // Send a GET request to <ESP_IP>/update?state=<inputMessage>
  server.on("/update", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage3;
    String inputParam3;
    // GET input1 value on <ESP_IP>/update?state=<inputMessage>
    if (request->hasParam(PARAM_INPUT_3)) {
      inputMessage = request->getParam(PARAM_INPUT_3)->value();
      inputParam = PARAM_INPUT_3;
      digitalWrite(output, inputMessage.toInt());
      ledState3 = !ledState3;
    }
    else {
      inputMessage3 = "No message sent";
      inputParam3 = "none";
    }
    Serial.println(inputMessage3);
    request->send(200, "text/plain", "OK");
  });

  // Send a GET request to <ESP_IP>/state
  server.on("/state", HTTP_GET, [] (AsyncWebServerRequest *request) {
    request->send(200, "text/plain", String(digitalRead(output1)).c_str());
  });

  // Send a GET request to <ESP_IP>/state
  server.on("/state", HTTP_GET, [] (AsyncWebServerRequest *request) {
    request->send(200, "text/plain", String(digitalRead(output2)).c_str());
  });
  // Send a GET request to <ESP_IP>/state
  server.on("/state", HTTP_GET, [] (AsyncWebServerRequest *request) {
    request->send(200, "text/plain", String(digitalRead(output3)).c_str());
  });
  // Start server
  server.begin();

}

void loop(){
  buttonState1 = digitalRead(buttonPin1);
if (buttonState1 != lastButtonState1) {
  lastDebounceTime = millis();
}
if ((millis() - lastDebounceTime) > debounceDelay) {
  if (buttonState1 != ledState1) {
    ledState1 = buttonState1;
    digitalWrite(output1, ledState1);
  }
}
lastButtonState1 = buttonState1;

buttonState2 = digitalRead(buttonPin2);
if (buttonState2 != lastButtonState2) {
  lastDebounceTime = millis();
}
if ((millis() - lastDebounceTime) > debounceDelay) {
  if (buttonState2 != ledState2) {
    ledState2 = buttonState2;
    digitalWrite(output2, ledState2);
  }
}
lastButtonState2 = buttonState2;

buttonState3 = digitalRead(buttonPin3);
if (buttonState3 != lastButtonState3) {
  lastDebounceTime = millis();
}
if ((millis() - lastDebounceTime) > debounceDelay) {
  if (buttonState3 != ledState3) {
    ledState3 = buttonState3;
    digitalWrite(output3, ledState3);
  }
}
lastButtonState3 = buttonState3;

}
