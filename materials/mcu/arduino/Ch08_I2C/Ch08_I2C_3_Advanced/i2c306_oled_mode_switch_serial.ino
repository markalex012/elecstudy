#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
char mode = 'a';

void setup() {
  Serial.begin(9600);
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  Serial.println("Send a,b,c to change OLED screen mode.");
}

void loop() {
  if (Serial.available() > 0) {
    mode = Serial.read();
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  if (mode == 'a') {
    display.println("Mode A");
  }

  if (mode == 'b') {
    display.println("Mode B");
  }

  if (mode == 'c') {
    display.println("Mode C");
  }

  display.display();
  delay(200);
}
