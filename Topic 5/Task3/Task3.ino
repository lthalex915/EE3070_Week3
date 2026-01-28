#include "ThingSpeak.h"
#include "WiFiEsp.h"

char ssid[] = "EE3070_P1615_1";
char pass[] = "EE3070P1615";

// ThingSpeak settings
unsigned long myChannelNumber = 3241802;
const char* myReadAPIKey = "IP79FML35F1SP0S2";

#define ESP_BAUDRATE 115200
#define BUTTON_PIN 2

WiFiEspClient client;
int lastButtonState = LOW;

void setup() {
  Serial.begin(115200);
  Serial1.begin(ESP_BAUDRATE);
  pinMode(BUTTON_PIN, INPUT);
  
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
  int buttonState = digitalRead(BUTTON_PIN);
  
  // Trigger on rising edge (LOW to HIGH)
  if (buttonState == HIGH && lastButtonState == LOW) {
    Serial.println("Button pressed - Reading data...");
    
    // Read field 1
    float fieldValue = ThingSpeak.readFloatField(myChannelNumber, 1, myReadAPIKey);
    int statusCode = ThingSpeak.getLastReadStatus();
    
    if (statusCode == 200) {
      // Get created time
      String createdAt = ThingSpeak.readCreatedAt(myChannelNumber, myReadAPIKey);
      
      Serial.print("Value: "); Serial.println(fieldValue);
      Serial.print("Created at: "); Serial.println(createdAt);
    } else {
      Serial.print("Read failed. Error: "); Serial.println(statusCode);
    }
    
    delay(500);  // Debounce
  }
  
  lastButtonState = buttonState;
  delay(50);
}