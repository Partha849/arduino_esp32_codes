#include <WiFi.h>
#include <HTTPClient.h>

#define PIN_MQ135 34
const char* ssid = "vivo Y56 5G";   
const char* password = "partha sarathi tripathy";
const char* apiKey = "X27X2C7VVK6D7H48";

const char* server = "http://api.thingspeak.com/update"; 

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);
  
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nConnected to WiFi!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if(WiFi.status() == WL_CONNECTED){
    float sensorValue = analogRead(PIN_MQ135);
    HTTPClient http;
    String url = String(server) + "?api_key=" + apiKey + "&field1" + String(sensorValue);
    http.begin(url);
    int httpCode = http.GET(); 
    if (httpCode > 0) {
      Serial.println("Data sent to ThingSpeak");
      Serial.println("Response code: " + String(httpCode));
    } 
    else {
      Serial.println("Failed to send data");
    }
    
    http.end(); 
  }
  else{
    Serial.println("WiFi not connect!!!!");
  }
  delay(5000);
}


