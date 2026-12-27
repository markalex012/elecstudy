#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
DeviceAddress sensorAddress = { 0x28, 0xFF, 0x1C, 0x60, 0x93, 0x16, 0x03, 0x5A };

void setup() {
  Serial.begin(9600);
  sensors.begin();
  Serial.println("Read specific sensor by address");
}

void loop() {
  sensors.requestTemperatures();
  Serial.print("Specific sensor = ");
  Serial.println(sensors.getTempC(sensorAddress));
  delay(1000);
}
