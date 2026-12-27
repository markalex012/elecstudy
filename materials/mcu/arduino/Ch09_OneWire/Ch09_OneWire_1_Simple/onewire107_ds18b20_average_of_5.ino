#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float sum = 0.0;
  int i;

  for (i = 0; i < 5; i++) {
    sensors.requestTemperatures();
    sum += sensors.getTempCByIndex(0);
    delay(200);
  }

  Serial.print("Average temp = ");
  Serial.println(sum / 5.0);
}
