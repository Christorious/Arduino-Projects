
#include "Wire.h" //allows communication over i2c devices
//#include "LiquidCrystal_I2C.h" //allows interfacing with LCD screens

const int pressureInput = A0; //select the analog input pin for the pressure transducer
const int pressureZero = 110; //analog reading of pressure transducer at 0psi
const int pressureMax = 966; //analog reading of pressure transducer at 100psi
const int pressuretransducermaxPSI = 100; //psi value of transducer being used
const int baudRate = 9600; //constant integer to set the baud rate for serial monitor
const int sensorreadDelay = 500; //constant integer to set the sensor read delay in milliseconds
float voltage = 0; //the voltage from equation of a line
float pressureValue = 0; //variable to store the value coming from the pressure transducer

//LiquidCrystal_I2C lcd(0x3f, 20, 4); //sets the LCD I2C communication address; format(address, columns, rows)

void setup() //setup routine, runs once when system turned on or reset
{
  Serial.begin(baudRate); //initializes serial communication at set baud rate bits per second
  //lcd.begin(); //initializes the LCD screen
}

void loop() //loop routine runs over and over again forever
{
  pressureValue = analogRead(pressureInput); //reads value from input pin and assigns to variable
  pressureValue = ((pressureValue-pressureZero)*pressuretransducermaxPSI)/(pressureMax-pressureZero); //conversion equation to convert analog reading to psi
  voltage = (5./1024.)*pressureValue;
  Serial.print("Pressure:"); //prints label
  Serial.print(pressureValue, 1); //prints value from previous line to serial
  Serial.println(" psi"); //prints label to serial
  //Serial.print(pressureInput, 0); //sets cursor to column 0, row 0
  Serial.print("Voltage:");// prints the voltage label
  Serial.print(voltage, 1); //prints pressure value to lcd screen, 1 digit on float
  Serial.println(" v"); //prints label after value
  //Serial.print("   "); //to clear the display after large values or negatives
  delay(sensorreadDelay); //delay in milliseconds between read values
}
