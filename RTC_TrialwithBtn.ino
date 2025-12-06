#include <Wire.h>
#include <RTClib.h>

// Pin definitions
const int BUTTON1_PIN = 0;//D3
const int BUTTON2_PIN = 2;//D4
const int BUTTON3_PIN = 14;//D5
const int LED1_PIN = 12;//D6
const int LED2_PIN = 13;//D7
const int LED3_PIN = 15;//D8
const int RTC_SDA_PIN = 4;//D2
const int RTC_SCL_PIN = 5;//D1

// RTC object
RTC_DS3231 rtc;

void setup() {
  // Serial port for debugging purposes
Serial.begin(9600);
 
  // Set pin modes
  pinMode(BUTTON1_PIN, INPUT_PULLUP);
  pinMode(BUTTON2_PIN, INPUT_PULLUP);
  pinMode(BUTTON3_PIN, INPUT_PULLUP);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(LED3_PIN, OUTPUT);
  
  // Initialize I2C interface for RTC
  Wire.begin(RTC_SDA_PIN, RTC_SCL_PIN);
  
  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("Failed to initialize RTC");
    while (1);
  }
  
  // Set RTC time to compile time
  rtc.adjust(DateTime(__DATE__, __TIME__));
}

void loop() {
  // Read button states and control LEDs
  if (digitalRead(BUTTON1_PIN) == LOW) {
    digitalWrite(LED1_PIN, HIGH);
  } else {
    digitalWrite(LED1_PIN, LOW);
  }
  
  if (digitalRead(BUTTON2_PIN) == LOW) {
    digitalWrite(LED2_PIN, HIGH);
  } else {
    digitalWrite(LED2_PIN, LOW);
  }
  
  if (digitalRead(BUTTON3_PIN) == LOW) {
    digitalWrite(LED3_PIN, HIGH);
  } else {
    digitalWrite(LED3_PIN, LOW);
  }
  
  // Read RTC time and print to serial
  DateTime now = rtc.now();
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(' ');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.print(now.second(), DEC);
  Serial.println();
  
  delay(100);
}
