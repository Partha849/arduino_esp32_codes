#include <HardwareSerial.h>
#include <hpma115S0.h>

int pm2_5, pm10;

// Use HardwareSerial on ESP32
#define RX_PIN 16  // ESP32 RX (connect to sensor TX)
#define TX_PIN 17  // ESP32 TX (connect to sensor RX)
HardwareSerial hpmaSerial(2);  // Use UART2 on ESP32

// Create an instance of the hpma115S0 library
HPMA115S0 hpma115S0(hpmaSerial);

void setup() {
    Serial.begin(115200);  // Debugging via USB
    hpmaSerial.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);  // Correct UART2 setup
    delay(5000);
    
    Serial.println("Starting sensor...");
    
    if (hpma115S0.Init()) {
        Serial.println("Sensor initialized.");
        delay(1000);
        
        if (hpma115S0.StartParticleMeasurement()) {
            Serial.println("Particle measurement started.");
        } else {
            Serial.println("Failed to start measurement!");
        }
    } else {
        Serial.println("Sensor initialization failed!");
    }
}

void loop() {
    if (hpma115S0.ReadParticleMeasurement(&pm2_5, &pm10)) {
        Serial.print("PM2.5: ");
        Serial.println(pm2_5);
        Serial.print("PM10: ");
        Serial.println(pm10);
    } else {
        Serial.println("Failed to read sensor data!");
    }
    
    delay(1000);
}
