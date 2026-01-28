#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int squareX = 0;           // Starting X position
int squareY = 22;          // Centered vertically: (64-20)/2 = 22
int squareSize = 20;
int direction = 1;         // 1 = moving right, -1 = moving left
int speed = 2;             // Pixels per frame

void setup() {
  Serial.begin(9600);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
}

void loop() {
  display.clearDisplay();
  
  // Draw the solid square
  display.fillRect(squareX, squareY, squareSize, squareSize, SSD1306_WHITE);
  
  display.display();
  
  // Update position
  squareX += direction * speed;
  
  // Check boundaries and reverse direction
  if(squareX + squareSize >= SCREEN_WIDTH) {
    squareX = SCREEN_WIDTH - squareSize;
    direction = -1;  // Move left
  }
  if(squareX <= 0) {
    squareX = 0;
    direction = 1;   // Move right
  }
  
  delay(30);  // Control animation speed
}