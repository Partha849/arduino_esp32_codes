#include <BluetoothSerial.h>
#include <ArduinoJson.h>

BluetoothSerial SerialBT;

const int sensorPin = 34;  // ADC pin connected to LM35
const String sensorID = "sensor_bluetooth";

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_BT");
}

void loop() {
  float temperatureC = readTemperature();

  // Create JSON object
  StaticJsonDocument<100> jsonDoc;
  jsonDoc["sensor_id"] = sensorID;
  jsonDoc["temperature"] = temperatureC;

  // Serialize to string
  String jsonOutput;
  serializeJson(jsonDoc, jsonOutput);

  // Send over Bluetooth
  SerialBT.println(jsonOutput);
  Serial.println(jsonOutput);

  delay(5000);  // Send every 2 seconds
}

float readTemperature() {
  int analogVal = analogRead(sensorPin);
  float voltage = (analogVal / 4095.0) * 3.3; // ESP32 ADC: 12-bit, 0–3.3V
  float tempCt = voltage * 100.0;
  float tempC = random(20,30);              // LM35: 10mV per °C
  return tempC;
}
