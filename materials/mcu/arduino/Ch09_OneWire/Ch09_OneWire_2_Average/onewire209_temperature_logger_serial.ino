#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
unsigned long sample = 0;

void setup() {
  Serial.begin(9600);
  sensors.begin();
  Serial.println("Sample,TempC");
}

void loop() {
  sensors.requestTemperatures();
  Serial.print(sample);
  Serial.print(",");
  Serial.println(sensors.getTempCByIndex(0));
  sample++;
  delay(1000);
}
