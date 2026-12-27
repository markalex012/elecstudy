#include <OneWire.h>
#include <DallasTemperature.h>

const int relayPin = 8;
OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
int relayState = LOW;

void setup() {
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  if (tempC > 28.0) {
    relayState = HIGH;
  }

  if (tempC < 26.0) {
    relayState = LOW;
  }

  digitalWrite(relayPin, relayState);

  Serial.print("Temp = ");
  Serial.print(tempC);
  Serial.print(" Relay = ");
  Serial.println(relayState);
  delay(1000);
}
