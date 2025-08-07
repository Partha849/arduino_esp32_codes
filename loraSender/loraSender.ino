#include <SPI.h>
#include <RadioLib.h>

// Custom VSPI pinout for ESP32
#define LORA_SCK     18
#define LORA_MISO    19
#define LORA_MOSI    23
#define LORA_SS      5    // LoRa CS
#define LORA_RST     14   // LoRa Reset
#define LORA_DIO0    26   // LoRa DIO0 (IRQ)
#define LED_BUILTIN  2    // Onboard LED

// Custom SPI instance
SPIClass spiLoRa(VSPI);

// Global pointer to LoRa module (RA-02 = SX1278)
SX1278* lora = nullptr;

// Track if LoRa is initialized
bool loraInitialized = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  // 🟢 Initialize custom SPI with explicitly defined pins
  spiLoRa.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);

  // 🟢 Create LoRa object AFTER SPI is ready
  lora = new SX1278(new Module(LORA_SS, LORA_DIO0, LORA_RST, -1, spiLoRa));

  reconnectLoRa();
}

void loop() {
  if (!loraInitialized) {
    reconnectLoRa();
    delay(2000);
    return;
  }

  // Simulated sensor data
  float temperature = 25.0 + (random(-50, 50) / 10.0);
  String payload = String(temperature, 2);

  Serial.println("📡 Sending temperature: " + payload);
  digitalWrite(LED_BUILTIN, HIGH);

  int state = lora->transmit(payload);

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("✅ Packet sent successfully!");
  } else {
    Serial.print("❌ Failed to send packet. Error code: ");
    Serial.println(state);
    loraInitialized = false;
  }

  digitalWrite(LED_BUILTIN, LOW);
  delay(3000);
}

void reconnectLoRa() {
  Serial.println("🔄 Attempting LoRa initialization...");

  // LoRa frequency for India = 866 MHz
  int state = lora->begin(
    433.0,    // Frequency
    125.0,    // Bandwidth (kHz)
    9,        // Spreading Factor
    7,        // Coding Rate (4/7)
    0x34,     // Sync Word
    8,        // Preamble length
    20,       // Max TX Power (dBm)
    true      // CRC enabled
  );

  if (state == RADIOLIB_ERR_NONE) {
    Serial.println("✅ LoRa init succeeded.");
    loraInitialized = true;
  } else {
    Serial.print("❌ LoRa init failed. Code: ");
    Serial.println(state);

    // Blink LED 3 times to indicate failure
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_BUILTIN, HIGH);
      delay(200);
      digitalWrite(LED_BUILTIN, LOW);
      delay(200);
    }
  }
}
