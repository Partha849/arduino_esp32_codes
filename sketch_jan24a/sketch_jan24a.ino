float sensorValue;
float tempValue;
int adc = 1023;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

}

void loop() {
  // put your main code here, to run repeatedly:
  sensorValue = analogRead(0);
  tempValue = analogRead(2);
  float val = (tempValue/float(adc))*5.0;
  float T = val * 100;;

  //digitalValue = digitalRead(2);
  if(sensorValue > 170.0){
    digitalWrite(LED_BUILTIN,HIGH);
  }
  else{
    digitalWrite(LED_BUILTIN,LOW);
  }
  //Serial.println(sensorValue,DEC);
  Serial.println("ppm :");
  Serial.println(sensorValue);
  Serial.println("temprature :");
  Serial.println(T);
  delay(1000);

}
