#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  sensors.requestTemperatures();

  Serial.print("T0 = ");
  Serial.print(sensors.getTempCByIndex(0));
  Serial.print("  T1 = ");
  Serial.println(sensors.getTempCByIndex(1));
  delay(1000);
}
