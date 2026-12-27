#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); float alarmValue=30.0;
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ if(Serial.available()) alarmValue=Serial.parseFloat(); sensors.requestTemperatures(); float t=sensors.getTempCByIndex(0); Serial.println(t > alarmValue ? "ALARM" : "NORMAL"); delay(700); }
