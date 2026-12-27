#include <OneWire.h>
#include <DallasTemperature.h>

const int oneWireBus = 2;
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
  Serial.println("DS18B20 basic serial demo");
}

void loop() {
  sensors.requestTemperatures();
  Serial.print("Temperature = ");
  Serial.print(sensors.getTempCByIndex(0));
  Serial.println(" C");
  delay(1000);
}
