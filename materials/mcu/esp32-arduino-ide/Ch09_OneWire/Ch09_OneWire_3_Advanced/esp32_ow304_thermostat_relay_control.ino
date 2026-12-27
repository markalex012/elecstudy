#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); const int relayPin=27;
void setup(){ sensors.begin(); pinMode(relayPin,OUTPUT); }
void loop(){ sensors.requestTemperatures(); digitalWrite(relayPin, sensors.getTempCByIndex(0) < 24.0); delay(1000); }
