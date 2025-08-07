#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// WiFi credentials
const char* ssid = "vivo Y56 5G";
const char* password = "partha sarathi tripathy";

// MQTT broker details (your Raspberry Pi IP and port)
const char* mqtt_server = "192.168.83.199";
const int mqtt_port = 1883;
const char* mqtt_topic = "sensors/test";

// LM35 connected to analog pin
const int lm35Pin = 35;  // GPIO36 (VP) on ESP32

WiFiClient espClient;
PubSubClient client(espClient);

// Connect to Wi-Fi
void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected. IP address: ");
  Serial.println(WiFi.localIP());
}

// Connect to MQTT broker
void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" — retrying in 5 seconds");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // Read raw analog value and convert to temperature in °C
  int analogValue = analogRead(lm35Pin);
  float voltage = analogValue * (3.3 / 4095.0); // ESP32 ADC 12-bit resolution
  float temperatureC = voltage * 100.0;         // 10 mV per °C

  // Create JSON object
  StaticJsonDocument<200> jsonDoc;
  jsonDoc["temperature"] = temperatureC;

  char jsonBuffer[256];
  serializeJson(jsonDoc, jsonBuffer);

  // Print and publish
  Serial.print("Publishing JSON: ");
  Serial.println(jsonBuffer);

  client.publish(mqtt_topic, jsonBuffer);

  delay(5000); // Wait 10 seconds before next reading
}

