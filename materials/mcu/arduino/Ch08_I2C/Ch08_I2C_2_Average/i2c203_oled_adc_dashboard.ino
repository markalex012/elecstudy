#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
const int sensorPin = A0;

void setup() {
  Wire.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  int value = analogRead(sensorPin);

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("ADC value:");
  display.setCursor(0, 16);
  display.print(value);
  display.setCursor(0, 32);
  display.print("Percent:");
  display.setCursor(0, 48);
  display.print(map(value, 0, 1023, 0, 100));
  display.print("%");
  display.display();
  delay(200);
}
