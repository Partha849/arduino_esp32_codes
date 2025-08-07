#include <SPI.h>
#include <LoRa.h>
#include <ArduinoJson.h>

// LoRa pins (adjust if your board differs)
#define LORA_SS   18
#define LORA_RST  14
#define LORA_DIO0 26

// LoRa frequency (choose 915E6, 868E6, or 433E6 for your region)
const long LORA_FREQ = 915E6;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // Initialize LoRa
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("ERROR: LoRa init failed");
    while (1);
  }
  Serial.println("LoRa initialized at " + String(LORA_FREQ/1E6) + " MHz");
}

void loop() {
  // --- 1) Read or simulate sensor data ---
  float temperature = random(200, 300) / 10.0;  // e.g. 20.0–30.0 °C
  int humidity     = random(40, 80);            // e.g. 40–80 %

  // --- 2) Build JSON ---
  StaticJsonDocument<128> doc;
  doc["device_id"]   = "esp32-node-1";
  doc["timestamp"]   = millis();  // ms since boot
  doc["temperature"] = temperature;
  doc["humidity"]    = humidity;

  String payload;
  serializeJson(doc, payload);

  // --- 3) Send over LoRa ---
  LoRa.beginPacket();
  LoRa.print(payload);
  LoRa.endPacket();

  Serial.println("Sent JSON: " + payload);
  delay(5000);  // send every 5 seconds
}
