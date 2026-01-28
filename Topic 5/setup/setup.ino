#include "ThingSpeak.h"
#include "WiFiEsp.h"

// WiFi credentials
char ssid[] = "EE3070_P1615_1";
char pass[] = "EE3070P1615";

// ThingSpeak settings
unsigned long myChannelNumber = 3241802;
const char* myWriteAPIKey = "F83OW7XJY36JS88N";
const char* myReadAPIKey = "IP79FML35F1SP0S2";

#define ESP_BAUDRATE 115200

WiFiEspClient client;
int status = WL_IDLE_STATUS;

void setup() {
  Serial.begin(115200);      // Debug serial
  Serial1.begin(ESP_BAUDRATE); // ESP8266 serial
  
  // Initialize ESP module
  WiFi.init(&Serial1);
  
  // Connect to WiFi
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    Serial.print(".");
    delay(5000);
  }
  Serial.println("\nConnected!");
  
  // Initialize ThingSpeak
  ThingSpeak.begin(client);
}

void loop() {
  // --- WRITE DATA TO THINGSPEAK ---
  int randomValue1 = random(0, 100);
  int randomValue2 = random(0, 100);
  
  // Set fields
  ThingSpeak.setField(1, randomValue1);
  ThingSpeak.setField(2, randomValue2);
  
  // Write to channel
  int writeStatus = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  
  if (writeStatus == 200) {
    Serial.println("Data uploaded successfully!");
    Serial.print("Field 1: "); Serial.println(randomValue1);
    Serial.print("Field 2: "); Serial.println(randomValue2);
  } else {
    Serial.print("Upload failed. Error: ");
    Serial.println(writeStatus);
  }
  
  // --- READ DATA FROM THINGSPEAK ---
  float readValue = ThingSpeak.readFloatField(myChannelNumber, 1, myReadAPIKey);
  int statusCode = ThingSpeak.getLastReadStatus();
  
  if (statusCode == 200) {
    Serial.print("Read value: ");
    Serial.println(readValue);
  } else {
    Serial.print("Read failed. Error: ");
    Serial.println(statusCode);
  }
  
  // Wait 15+ seconds (ThingSpeak free account limit)
  delay(20000);
}