#include <WiFiS3.h>

const char* ssid = "YourWiFiSSID";       // Replace with your WiFi SSID
const char* password = "YourWiFiPassword"; // Replace with your WiFi Password

void setup() {
  Serial.begin(115200);
  while (!Serial); // Wait for Serial Monitor

  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  int timeout = 10; // Timeout counter (10 seconds)
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(1000);
    Serial.print(".");
    timeout--;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Connected to WiFi!");
    Serial.print("📶 IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ Failed to connect. Check DIP switches and credentials.");
  }
}

void loop() {
  // Add any WiFi-based functionality here
}
