#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); if(sensors.getDeviceCount()>=2){ Serial.print("Zone1 "); Serial.print(sensors.getTempCByIndex(0)); Serial.print(" Zone2 "); Serial.println(sensors.getTempCByIndex(1)); } delay(1000); }
