#include<SPI.h>
volatile bool received;
volatile int slaveReceived,slaveSend;
int number;
void setup() {
  Serial.begin(9600);
  pinMode(LED_BUILTIN,OUTPUT);
  pinMode(MISO,OUTPUT);
  SPCR |= _BV(SPE);
  received = false;
  SPI.attachInterrupt();

}
ISR (SPI_STC_vect)                         
{
  slaveReceived = SPDR;         
  received = true;                     
}

void loop() {
  if(received){
    if(slaveReceived == 1){
      digitalWrite(LED_BUILTIN,HIGH);
      Serial.println("Slave LED ON");
    }
    else{
      digitalWrite(LED_BUILTIN,LOW);
      Serial.println("Slave LED LOW");
    }
    if(Serial.available() > 0){
    number = Serial.parseInt();
    Serial.println(number);
    }
    slaveSend = number;
    SPDR = slaveSend;
    delay(2000);
  }

}
