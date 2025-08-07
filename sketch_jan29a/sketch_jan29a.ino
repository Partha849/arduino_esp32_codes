const int trig_pin = 8;
const int echo_pin = 7;
void setup() {
  pinMode(trig_pin,OUTPUT);
  pinMode(echo_pin,INPUT);
  digitalWrite(trig_pin,LOW);
  Serial.begin(9600);

}

void loop() {
  float timing = 0.0;
  float distance = 0.0;
  digitalWrite(trig_pin,LOW);
  delayMicroseconds(2);
  digitalWrite(trig_pin,HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_pin,LOW);
  timing = pulseIn(echo_pin,HIGH);
  distance = (timing * 0.034)/2.0;
  Serial.println("the distance of the nearest object is:");
  Serial.println(distance);
  Serial.println("cm");
  delay(3000);
}
