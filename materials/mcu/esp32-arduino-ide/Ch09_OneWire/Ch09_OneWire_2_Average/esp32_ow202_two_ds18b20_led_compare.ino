#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); const int ledA=2, ledB=4;
void setup(){ sensors.begin(); pinMode(ledA,OUTPUT); pinMode(ledB,OUTPUT); }
void loop(){ sensors.requestTemperatures(); float a=sensors.getTempCByIndex(0); float b=sensors.getTempCByIndex(1); digitalWrite(ledA,a>b); digitalWrite(ledB,b>a); delay(800); }
