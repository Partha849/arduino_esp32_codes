#include <WiFi.h>
#include "ThingSpeak.h"

// WiFi credentials
const char* ssid = "vivo Y56 5G";  
const char* password = "partha sarathi tripathy";   

WiFiClient client;

// ThingSpeak settings
unsigned long myChannelNumber = 2860361;
const char* myWriteAPIKey = "4N76D6R1DOBX19NN";

// Timer settings
unsigned long lastTime = 0;
const unsigned long timerDelay = 30000;

// MQ-135 sensor pin
#define PIN_MQ135 34

void setup() {
    Serial.begin(115200);

    // Set ESP32 to WiFi client mode
    WiFi.mode(WIFI_STA);
    
    connectWiFi();
    
    // Initialize ThingSpeak
    ThingSpeak.begin(client);
}

void loop() {
    if ((millis() - lastTime) > timerDelay) {
        
        // Ensure WiFi is connected
        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("WiFi disconnected! Reconnecting...");
            WiFi.reconnect();  // Use reconnect instead of WiFi.begin()
        }

        // Read sensor data
        float ppm = MQ135value();
        
        // Send data to ThingSpeak
        int response = ThingSpeak.writeField(myChannelNumber, 1, ppm, myWriteAPIKey);

        if (response == 200) {
            Serial.println("Channel update successful.");
        } else {
            Serial.println("Problem updating channel. HTTP error code: " + String(response));
        }

        lastTime = millis();
    }
}

// Function to connect to WiFi with timeout
void connectWiFi() {
    Serial.print("Connecting to WiFi...");
    WiFi.begin(ssid, password);

    unsigned long startAttemptTime = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 20000) { // 20s timeout
        Serial.print(".");
        delay(500);
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nConnected to WiFi!");
        Serial.print("IP Address: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("\nFailed to connect to WiFi.");
    }
}

// Function to read and convert MQ-135 sensor data
float MQ135value() {
    int rawValue = analogRead(PIN_MQ135); // Read ADC value
    float voltage = rawValue * (3.3 / 4095.0);  // Convert ADC to voltage
    float ppm = voltage * 1000;  // Approximate scaling (needs calibration)
    
    Serial.print("Raw sensor value: ");
    Serial.println(rawValue);
    Serial.print("Voltage: ");
    Serial.println(voltage);
    Serial.print("PPM value: ");
    Serial.println(ppm);

    return ppm;
}

