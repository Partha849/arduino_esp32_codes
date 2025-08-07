#include <WiFiS3.h>

void setup() {
    Serial.begin(115200);
    
    wifiManager.autoConnect("ESP8266_Setup");  // Wi-Fi setup AP name

    Serial.println("Connected to Wi-Fi!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

void loop() {
    // Your main code here
}
