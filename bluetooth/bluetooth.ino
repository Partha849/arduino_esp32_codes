#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
#include <ArduinoJson.h>

#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "abcd1234-1a2b-3c4d-5e6f-1234567890ab"

BLECharacteristic *jsonCharacteristic;

void setup() {
  Serial.begin(115200);
  BLEDevice::init("ESP32_BLE_Sensor");
  BLEServer *pServer = BLEDevice::createServer();

  BLEService *pService = pServer->createService(SERVICE_UUID);
  jsonCharacteristic = pService->createCharacteristic(
                        CHARACTERISTIC_UUID,
                        BLECharacteristic::PROPERTY_NOTIFY
                      );
  // Add descriptor so central can subscribe
  jsonCharacteristic->addDescriptor(new BLE2902());

  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising-> addServiceUUID(SERVICE_UUID);
  pAdvertising->start();

  Serial.println("BLE Peripheral started, waiting for client to subscribe...");
}

void loop() {
  // Simulate some sensor data
  float temperature = random(200, 300) / 10.0;
  int humidity = random(40, 80);

  // Build JSON
  StaticJsonDocument<128> doc;
  doc["temperature"] = temperature;
  doc["humidity"] = humidity;
  String jsonStr;
  serializeJson(doc, jsonStr);

  // Send notification
  jsonCharacteristic->setValue(jsonStr.c_str());
  jsonCharacteristic->notify();
  Serial.println("Notified: " + jsonStr);

  delay(1000);  // send every 1 second
}
