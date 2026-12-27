#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
  sensors.setWaitForConversion(false);
}

void loop() {
  sensors.requestTemperatures();
  delay(750);
  Serial.print("Async temp = ");
  Serial.println(sensors.getTempCByIndex(0));
  delay(500);
}
