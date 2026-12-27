#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  int i;

  sensors.requestTemperatures();

  for (i = 0; i < sensors.getDeviceCount(); i++) {
    float t = sensors.getTempCByIndex(i);
    Serial.print("Sensor ");
    Serial.print(i);
    Serial.print(" = ");
    Serial.println(t);

    if (t > 30.0) {
      Serial.println("ALARM: high temperature");
    }
  }

  delay(1000);
}
