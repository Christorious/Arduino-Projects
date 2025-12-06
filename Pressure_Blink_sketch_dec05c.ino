void setup() {
  // put your setup code here, to run once:
 
  Serial.begin(9600); 
  pinMode(3,OUTPUT);
//  pinMode(3,INPUT);

}

void loop() {
  // put your main code here, to run repeatedly:
    digitalWrite(3,HIGH);
    delay(5000);
   Serial.println  ("Cut");
    digitalWrite(3,LOW);
    delay(5000);
 
}
