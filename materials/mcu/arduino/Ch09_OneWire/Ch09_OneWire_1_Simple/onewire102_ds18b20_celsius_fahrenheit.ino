#include <OneWire.h>
#include <DallasTemperature.h>

const int oneWireBus = 2;
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float c;
  float f;

  sensors.requestTemperatures();
  c = sensors.getTempCByIndex(0);
  f = c * 9.0 / 5.0 + 32.0;

  Serial.print("C = ");
  Serial.print(c);
  Serial.print("  F = ");
  Serial.println(f);
  delay(1000);
}
