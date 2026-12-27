#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); const int buzzerPin=27;
void setup(){ sensors.begin(); }
void loop(){ sensors.requestTemperatures(); float t=sensors.getTempCByIndex(0); if(t>30) tone(buzzerPin,1500,120); delay(200); }
