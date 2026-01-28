#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  
  // Initialize OLED with I2C address 0x3C
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  
  display.clearDisplay();
  
  // Function 1: Draw a circle
  display.drawCircle(30, 32, 15, SSD1306_WHITE);
  
  // Function 2: Draw a filled rectangle
  display.fillRect(60, 20, 25, 25, SSD1306_WHITE);
  
  // Function 3: Display text
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(95, 28);
  display.println(F("Hi!"));
  
  display.display();
  delay(2000);
}

void loop() {
  // Empty
}