// #include <SPI.h>
// #include <LoRa.h>

// // LoRa pins for ESP32
// #define LORA_SCK     18
// #define LORA_MISO    19
// #define LORA_MOSI    23
// #define LORA_SS      5
// #define LORA_RST     14
// #define LORA_DIO0    26

// SPIClass customSPI(VSPI);  // Use VSPI bus

// void onReceive(int packetSize) {
//   if (packetSize == 0) return;

//   Serial.println("\n📦 --- Packet Received (onReceive) ---");

//   String incoming = "";
//   while (LoRa.available()) {
//     incoming += (char)LoRa.read();
//   }

//   Serial.print("Raw Data: ");
//   Serial.println(incoming);

//   // Parse as float instead of JSON
//   float temperature = incoming.toFloat();

//   // Validate float (handle non-numeric data)
//   if (temperature == 0 && incoming != "0" && incoming != "0.0") {
//     Serial.println("❌ Invalid float received.");
//     return;
//   }

//   Serial.println("✅ Parsed Temperature:");
//   Serial.print("Temperature : ");
//   Serial.println(temperature);

//   Serial.print("RSSI        : ");
//   Serial.println(LoRa.packetRssi());
//   Serial.print("SNR         : ");
//   Serial.println(LoRa.packetSnr());
// }

// void initializeLoRa() {
//   Serial.println("🔄 Attempting LoRa Initialization...");

//   // LoRa Reset Pulse
//   pinMode(LORA_RST, OUTPUT);
//   digitalWrite(LORA_RST, LOW);
//   delay(100);
//   digitalWrite(LORA_RST, HIGH);
//   delay(100);

//   // Initialize custom SPI
//   customSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
//   LoRa.setSPI(customSPI);
//   LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

//   while (!LoRa.begin(866E6)) {
//     Serial.println("❌ LoRa init failed. Retrying in 2s...");
//     delay(2000);
//   }

//   LoRa.setSyncWord(0x34);
//   LoRa.setSpreadingFactor(6);
//   LoRa.setSignalBandwidth(500E3);
//   LoRa.setCodingRate4(5);
//   LoRa.enableCrc();

//   // Set up receive callback
//   LoRa.onReceive(onReceive);
//   LoRa.receive();  // Put LoRa in receive mode

//   Serial.println("✅ LoRa Receiver Ready (Callback Mode).");
// }

// void setup() {
//   Serial.begin(115200);
//   delay(1000);
//   Serial.println("🔌 Starting LoRa Receiver...");

//   initializeLoRa();  // Connect with retry logic
// }

// void loop() {
//   // No polling needed — callback handles packets
// }
#include <SPI.h>
#include <LoRa.h>

// LoRa pins for ESP32
#define LORA_SCK     18
#define LORA_MISO    19
#define LORA_MOSI    23
#define LORA_SS      5
#define LORA_RST     14
#define LORA_DIO0    26  // Still define it, even if not used for interrupts

SPIClass customSPI(VSPI);  // Use VSPI bus

void initializeLoRa() {
  Serial.println("🔄 Attempting LoRa Initialization...");

  // LoRa Reset Pulse
  pinMode(LORA_RST, OUTPUT);
  digitalWrite(LORA_RST, LOW);
  delay(100);
  digitalWrite(LORA_RST, HIGH);
  delay(100);

  // Initialize custom SPI
  customSPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setSPI(customSPI);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);  // DIO0 unused in polling

  while (!LoRa.begin(866E6)) {
    Serial.println("❌ LoRa init failed. Retrying in 2s...");
    delay(2000);
  }

  LoRa.setSyncWord(0x34);
  LoRa.setSpreadingFactor(7);         // Use SF7 or higher for long range
  LoRa.setSignalBandwidth(125E3);     // 125 kHz for better sensitivity
  LoRa.setCodingRate4(5);             // 4/5 = default, change to 8 for more robust comms
  LoRa.enableCrc();

  Serial.println("✅ LoRa Receiver Ready (Polling Mode).");
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("🔌 Starting LoRa Receiver...");

  initializeLoRa();  // Connect with retry logic
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize > 0) {
    Serial.println("\n📦 --- Packet Received (Polling) ---");

    String incoming = "";
    while (LoRa.available()) {
      incoming += (char)LoRa.read();
    }

    Serial.print("Raw Data: ");
    Serial.println(incoming);

    float temperature = incoming.toFloat();

    // Validate float (handle non-numeric data)
    if (temperature == 0 && incoming != "0" && incoming != "0.0") {
      Serial.println("❌ Invalid float received.");
      return;
    }

    Serial.println("✅ Parsed Temperature:");
    Serial.print("Temperature : ");
    Serial.println(temperature);

    Serial.print("RSSI        : ");
    Serial.println(LoRa.packetRssi());
    Serial.print("SNR         : ");
    Serial.println(LoRa.packetSnr());
  }
}
