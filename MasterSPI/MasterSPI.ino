#include<SPI.h>
int number;
void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN,OUTPUT);
  SPI.begin();
  SPI.setClockDivider(SPI_CLOCK_DIV8);
  digitalWrite(SS,HIGH);
}

void loop() {
  if(Serial.available() > 0){
    number = Serial.parseInt();
    Serial.println(number);
  }
  int masterSend,masterReceive,x;
  digitalWrite(SS,LOW);
  masterSend = number;
  masterReceive = SPI.transfer(masterSend);
  if(masterReceive == 1 || number == 1){
    digitalWrite(LED_BUILTIN,HIGH);
    Serial.println("Slave LED ON");
  }
  else{
    digitalWrite(LED_BUILTIN,LOW);
    Serial.println("Slave LED LOW");
  }
  delay(2000);

}
