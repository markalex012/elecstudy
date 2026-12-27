#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float t0;
  float t1;

  sensors.requestTemperatures();
  t0 = sensors.getTempCByIndex(0);
  t1 = sensors.getTempCByIndex(1);

  Serial.print("Difference = ");
  Serial.println(t0 - t1);
  delay(1000);
}
