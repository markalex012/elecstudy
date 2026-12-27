#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); const int redPin=2, greenPin=4;
void setup(){ sensors.begin(); pinMode(redPin,OUTPUT); pinMode(greenPin,OUTPUT); }
void loop(){ sensors.requestTemperatures(); float t=sensors.getTempCByIndex(0); digitalWrite(redPin,t>30); digitalWrite(greenPin,t<=30); delay(700); }
