#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  Serial.begin(9600);
  sensors.begin();

  if (sensors.isParasitePowerMode()) {
    Serial.println("Parasite power mode detected");
  } else {
    Serial.println("Normal power mode detected");
  }
}

void loop() {
}
