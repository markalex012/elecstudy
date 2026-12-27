#include <OneWire.h>
#include <DallasTemperature.h>

const int oneWireBus = 2;
const int led1 = 8;
const int led2 = 9;
const int led3 = 10;
OneWire oneWire(oneWireBus);
DallasTemperature sensors(&oneWire);

void setup() {
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  Serial.begin(9600);
  sensors.begin();
}

void loop() {
  float tempC;

  sensors.requestTemperatures();
  tempC = sensors.getTempCByIndex(0);

  digitalWrite(led1, tempC < 20.0);
  digitalWrite(led2, tempC >= 20.0 && tempC < 30.0);
  digitalWrite(led3, tempC >= 30.0);

  Serial.print("Temperature = ");
  Serial.println(tempC);
  delay(800);
}
