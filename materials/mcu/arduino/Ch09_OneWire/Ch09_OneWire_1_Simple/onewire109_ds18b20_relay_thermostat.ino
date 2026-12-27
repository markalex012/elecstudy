#include <OneWire.h>
#include <DallasTemperature.h>

const int relayPin = 8;
OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  digitalWrite(relayPin, tempC > 28.0);

  Serial.print("Thermostat temp = ");
  Serial.println(tempC);
  delay(800);
}
