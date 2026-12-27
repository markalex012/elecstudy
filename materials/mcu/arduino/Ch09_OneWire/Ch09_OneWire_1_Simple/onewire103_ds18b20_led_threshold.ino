#include <OneWire.h>
#include <DallasTemperature.h>

const int oneWireBus = 2;
const int ledPin = 8;
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  digitalWrite(ledPin, tempC > 30.0);

  Serial.print("Temperature = ");
  Serial.println(tempC);
  delay(800);
}
