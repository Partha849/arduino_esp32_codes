#include <SoftwareSerial.h>
/*SoftwareSerial Serial1(0,1);*/
void setup(){
  Serial.begin(9600);
  /*Serial1.begin(9600);*/
}
void loop(){
  if(Serial.available()){
    Serial.println(Serial.readString());
  }
  delay(4000);
}