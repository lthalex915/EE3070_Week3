#include "ThingSpeak.h"
#include "WiFiEsp.h"

// WiFi credentials
char ssid[] = "EE3070_P1615_1";
char pass[] = "EE3070P1615";

// ThingSpeak settings
unsigned long myChannelNumber = 3241802;
const char* myWriteAPIKey = "F83OW7XJY36JS88N";

#define ESP_BAUDRATE 115200
WiFiEspClient client;
int uploadCount = 0;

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
  randomSeed(analogRead(0));
}

void loop() {
  if (uploadCount < 5) {
    int value1 = random(0, 100);
    int value2 = random(0, 100);
    
    ThingSpeak.setField(1, value1);
    ThingSpeak.setField(2, value2);
    
    int status = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
    
    if (status == 200) {
      uploadCount++;
      Serial.print("Upload #"); Serial.print(uploadCount);
      Serial.print(" - Field1: "); Serial.print(value1);
      Serial.print(", Field2: "); Serial.println(value2);
    } else {
      Serial.print("Failed. Error: "); Serial.println(status);
    }
    
    delay(60000);  // Wait 1 minute
  } else {
    Serial.println("All 5 uploads complete!");
    while(1);  // Stop
  }
}