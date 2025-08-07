#include<Wire.h>
int x = 0;
void setup() {
  Wire.begin();
  Serial.begin(9600);
  pinMode(LED_BUILTIN,OUTPUT);
}

void loop() {
  Wire.beginTransmission(9);
  Wire.write(x);
  Wire.endTransmission();
  Serial.println(x);
  x++;
  if(x > 6){
    x = 0;
  }
  delay(1000);
}
