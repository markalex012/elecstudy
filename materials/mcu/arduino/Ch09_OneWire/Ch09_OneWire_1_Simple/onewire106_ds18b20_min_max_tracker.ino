#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
float minTemp = 1000.0;
float maxTemp = -1000.0;

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  if (tempC < minTemp) {
    minTemp = tempC;
  }

  if (tempC > maxTemp) {
    maxTemp = tempC;
  }

  Serial.print("Now=");
  Serial.print(tempC);
  Serial.print(" Min=");
  Serial.print(minTemp);
  Serial.print(" Max=");
  Serial.println(maxTemp);
  delay(1000);
}
