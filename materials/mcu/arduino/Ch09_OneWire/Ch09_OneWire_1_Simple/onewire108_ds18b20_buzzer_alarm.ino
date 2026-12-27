#include <OneWire.h>
#include <DallasTemperature.h>

const int buzzerPin = 8;
OneWire oneWire(2);
DallasTemperature sensors(&oneWire);

void setup() {
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  if (tempC > 30.0) {
    tone(buzzerPin, 1200);
  } else {
    noTone(buzzerPin);
  }

  Serial.println(tempC);
  delay(500);
}
