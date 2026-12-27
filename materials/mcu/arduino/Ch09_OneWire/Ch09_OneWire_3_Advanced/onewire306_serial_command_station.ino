#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
char mode = 'c';

void setup() {
  Serial.begin(9600);
  sensors.begin();
  Serial.println("Send c for Celsius, f for Fahrenheit.");
}

void loop() {
  if (Serial.available() > 0) {
    mode = Serial.read();
  }

  sensors.requestTemperatures();
  float c = sensors.getTempCByIndex(0);

  if (mode == 'c') {
    Serial.print("C = ");
    Serial.println(c);
  }

  if (mode == 'f') {
    Serial.print("F = ");
    Serial.println(c * 9.0 / 5.0 + 32.0);
  }

  delay(1000);
}
