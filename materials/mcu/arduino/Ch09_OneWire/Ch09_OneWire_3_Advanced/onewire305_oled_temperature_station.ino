#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Wire.begin();
  sensors.begin();
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}

void loop() {
  sensors.requestTemperatures();

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(sensors.getTempCByIndex(0));
  display.println(" C");
  display.setTextSize(1);
  display.setCursor(0, 40);
  display.print("OneWire station");
  display.display();
  delay(1000);
}
