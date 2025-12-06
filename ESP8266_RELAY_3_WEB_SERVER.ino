#include "ESP8266WiFi.h"
#include "ESPAsyncWebServer.h"

// Set to true to define Relay as Normally Open (NO)
#define RELAY_NO    true

// Set number of relays
const int NUM_RELAYS = 3;


const int Buttons  =   3;

// Assign each GPIO to a relay and buttons
int relayGPIOs[NUM_RELAYS] = {14, 12, 13};
int buttonGPIOs[Buttons] =  {0, 2, 15};

// Variables will change:
int relayState[NUM_RELAYS];   // the current state of the output pin
int buttonState[Buttons];      // the current reading from the input pin
int lastButtonState[Buttons];  // the previous reading from the input pin



// Replace with your network credentials
const char*  ssid = "ESP8266";
const char*  password = "embedded-robotics";

const char* PARAM_INPUT_1 = "relay";  
const char* PARAM_INPUT_2 = "state";

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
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
  %BUTTONPLACEHOLDER%
<script>
  function toggleCheckbox(element) {
    var xhr = new XMLHttpRequest();
    if (element.checked) {
      xhr.open("GET","/update?state = 1", "/update?relay=" + element.id + "&state=1", true);
    } else {
      xhr.open("GET","/update?state = 0", "/update?relay=" + element.id + "&state=0", true);
    }
    xhr.send();
  }

  var intervalid;
  
  function updatePage() {
    var xhr = new XMLHttpRequest();
    xhr.onreadystatechange = function() {
      if (this.readyState == 4 && this.status == 200) {
        var response = JSON.parse(this.responseText);
        for (var i = 1; i <= 3; i++) {
          var checkbox = document.getElementById("relay" + i);
          checkbox.checked = response["relay" + i];
        }
      }
    };
    xhr.open("GET", "/state", true);
    xhr.send();
  }

  setInterval(updatePage, 1000);


setInterval(function ( ) {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      var inputChecked;
      var outputStateM;
      if( this.responseText == 1){ 
        inputChecked = true;
        outputStateM = "On";
      }
      else { 
        inputChecked = false;
        outputStateM = "Off";
      }
      document.getElementById("relayGPIOs[NUM_RELAYS-1]").checked = inputChecked;
      document.getElementById("relayStateValue").innerHTML = outputStateM;
    }
  };
  xhttp.open("GET", "/state", true);
  xhttp.send();
}, 1000 ) ;
</script>
</body>
</html>
)rawliteral";

// Replaces placeholder with button section in your web page
String processor(const String& var){
  //Serial.println(var);
  if(var == "BUTTONPLACEHOLDER"){
    String buttons ="";
    for(int i=1; i<=NUM_RELAYS; i++){
      String relayStateValue = getRelayState(i);
      buttons+= "<h4>Relay #" + String(i) + " - GPIO " + relayGPIOs[i-1] + "</h4><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"" + String(i) + "\" "+ relayStateValue +"><span class=\"slider\"></span></label>";
    }
    return buttons;
  }
  return String();
}

String getRelayState(int NUM_RELAYS){
  if(RELAY_NO){
    if(digitalRead(relayGPIOs[NUM_RELAYS-1])){
      return "";
    }
    else {
      return "checked";
    }
  }
  else {
    if(digitalRead(relayGPIOs[NUM_RELAYS-1])){
      return "checked";
    }
    else {
      return "";
    }
  }
  return "";
}

void setup(){
  // Serial port for debugging purposes
  Serial.begin(115200);

  // Set number of relays
const int NUM_RELAYS = 3;
// Initialize the states of all buttons and relays to LOW
for (int i = 0; i < NUM_RELAYS; i++) {
    relayState[i] = LOW;
};

const int Buttons  =   3;
for (int i = 0; i < Buttons; i++) {
    buttonState[i] = LOW;
    lastButtonState[i] = LOW;
};
  
  // Set all relays to off when the program starts - if set to Normally Open (NO), the relay is off when you set the relay to HIGH
  for(int i=1; i<=NUM_RELAYS; i++){
    pinMode(relayGPIOs[i-1], OUTPUT);
    if(RELAY_NO){
      digitalWrite(relayGPIOs[i-1],HIGH);
    }
    else{
      digitalWrite(relayGPIOs[i-1],LOW );
    }
  }
  
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.print("Access Point \"");
  Serial.print(ssid);
  Serial.println("\" started");
  Serial.print("IP address:\t");
  Serial.println(WiFi.softAPIP());


  // Route for root / web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send_P(200, "text/html", index_html, processor);
  });

  // Send a GET request to <ESP_IP>/update?relay=<inputMessage>&state=<inputMessage2>
  server.on("/update?relay", HTTP_GET, [] (AsyncWebServerRequest *request) {
    String inputMessage;
    String inputParam;
    String inputMessage2;
    String inputParam2;
    // GET input1 value on <ESP_IP>/update?relay=<inputMessage>
    if (request->hasParam(PARAM_INPUT_1) & request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_1)->value();
      inputParam = PARAM_INPUT_1;
      inputMessage2 = request->getParam(PARAM_INPUT_2)->value();
      inputParam2 = PARAM_INPUT_2;
      if(RELAY_NO){
        Serial.print("NO ");
        digitalWrite(relayGPIOs[inputMessage.toInt()-1], !inputMessage2.toInt());
        relayState[NUM_RELAYS] = !relayState[NUM_RELAYS];
      }
      else{
        Serial.print("NC ");
        digitalWrite(relayGPIOs[inputMessage.toInt()-1], inputMessage2.toInt());
      }
    }
    else {
      inputMessage = "No message sent";
      inputParam = "none";
    }
    Serial.println(inputMessage + inputMessage2);
    request->send(200, "text/plain", "OK");
  });

  // Send a GET request to <ESP_IP>/state
  server.on("/state?relay", HTTP_GET, [] (AsyncWebServerRequest *request) {
    request->send(200, "text/plain", String(digitalRead(relayGPIOs[NUM_RELAYS-1])).c_str());
  });
  // Start server
  server.begin();
}
  
void loop() {
     for (int i = 0; i < NUM_RELAYS; i++) {
        buttonState[i] = digitalRead(buttonGPIOs[i]);
        // check if the switch changed, debounce time is set by the loop delay
        if (buttonState[i] != lastButtonState[i]) {
            // delay for debounce time
            delay(50);
            // check again to make sure it's still changed
            buttonState[i] = digitalRead(buttonGPIOs[i]);
            if (buttonState[i] != lastButtonState[i]) {
                // toggle the state of the relay
                relayState[i] = !relayState[i];
                digitalWrite(relayGPIOs[i], relayState[i]);
            }
        }
        lastButtonState[i] = buttonState[i];
    }


}
