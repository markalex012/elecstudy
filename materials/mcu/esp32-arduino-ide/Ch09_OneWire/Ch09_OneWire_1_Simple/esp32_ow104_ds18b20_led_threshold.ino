#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
const int ledPin=2;
void setup(){ sensors.begin(); pinMode(ledPin,OUTPUT); }
void loop(){ sensors.requestTemperatures(); digitalWrite(ledPin, sensors.getTempCByIndex(0) > 30.0); delay(800); }
