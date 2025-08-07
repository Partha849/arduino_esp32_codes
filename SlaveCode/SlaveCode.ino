#include<Wire.h>
int x = 0;
void setup() {
  pinMode(LED_BUILTIN,OUTPUT);
  Wire.begin(9);
  Wire.onReceive(receiveEvent);
  Serial.begin(9600);
}
void receiveEvent(int bytes){
  x = Wire.read();
}
void loop() {
  if(x <= 3){
    digitalWrite(LED_BUILTIN,HIGH);
  }
  else{
    digitalWrite(LED_BUILTIN,LOW);
  }
  Serial.println(x);
  delay(1000);
}
