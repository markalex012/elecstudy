#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  Serial.print("Temp=");
  Serial.print(tempC);
  Serial.print("C  Percent=");
  Serial.println(map((int)(tempC * 10), 0, 500, 0, 100));
  delay(1000);
}
