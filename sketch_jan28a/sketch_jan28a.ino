#define ADC_VREF_mV    3300.0 // in millivolt
#define ADC_RESOLUTION 1024.0
#define PIN_LM35       A0
#define PIN_MQ135      A1
#define Vcc            5
void setup() {
  Serial.begin(9600);
}

void loop() {
  temp();
  MQ135value();
  
  
  delay(3000);
}
void temp() {
  // get the ADC value from the temperature sensor
  int adcVal = analogRead(PIN_LM35);
  // convert the ADC value to voltage in millivolt
  float milliVolt = adcVal * (ADC_VREF_mV / ADC_RESOLUTION);
  // convert the voltage to the temperature in Celsius
  float tempC = milliVolt / 10;
  float temp = tempC - 100;
  // convert the Celsius to Fahrenheit
  float tempF = temp * 9 / 5 + 32;

  // print the temperature in the Serial Monitor:
  
  Serial.println("the tempratur of the surrounding is:");
  Serial.println(tempC);

}
void MQ135value(){

  float sensorValue = analogRead(PIN_MQ135);

  if(sensorValue > 170.0){
    digitalWrite(LED_BUILTIN,HIGH);
  }
  else{
    digitalWrite(LED_BUILTIN,LOW);
  }
  // Serial.println("ppm value is:");
  // Serial.println(sensoValue);
}
void gasConcentration(float a,float b){
  MQ135value();
  float Vout = sensorValue(5.0/1023.0);
  float ratio = float(Vcc - Vout)/float(Vout);
  float ppm = a * pow(ratio,b);
  Serial.println("the ppm of the given gas is:");
  Serial.println(ppm);
}
void calc(c1,c2){

}
void correctedConcentration(float a,float b, float c1,float c2){
  gasConcentration(a,b);
  float newPpm = ppm + (c1 * c2);
  Serial.println("the ppm value adjuste to temprature and humidity is:");
  Serial.println(newPpm);
}