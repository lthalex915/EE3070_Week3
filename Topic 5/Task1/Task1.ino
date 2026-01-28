#include "ThingSpeak.h"
#include "WiFiEsp.h"

// WiFi credentials
char ssid[] = "EE3070_P1615_1";
char pass[] = "EE3070P1615";


// Public channel example (MathWorks weather station)
unsigned long weatherStationChannelNumber = 12397;
unsigned int temperatureFieldNumber = 4;

#define ESP_BAUDRATE 115200
WiFiEspClient client;

void setup() {
  Serial.begin(115200);
  Serial1.begin(ESP_BAUDRATE);
  WiFi.init(&Serial1);
  
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print("Connecting...");
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println("Connected!");
  
  ThingSpeak.begin(client);
}

void loop() {
  // Read from public channel (no API key needed)
  float temperature = ThingSpeak.readFloatField(weatherStationChannelNumber, temperatureFieldNumber);
  int statusCode = ThingSpeak.getLastReadStatus();
  
  if (statusCode == 200) {
    Serial.print("Temperature: ");
    Serial.println(temperature);
  } else {
    Serial.print("Error: ");
    Serial.println(statusCode);
  }
  
  delay(20000);
}