#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_BMP280 bmp;
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Wire.begin();
  bmp.begin(0x76);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print("Temp: ");
  display.print(bmp.readTemperature());
  display.println(" C");
  display.setCursor(0, 20);
  display.print("Pressure:");
  display.setCursor(0, 35);
  display.print(bmp.readPressure() / 100.0);
  display.println(" hPa");
  display.display();
  delay(1000);
}
