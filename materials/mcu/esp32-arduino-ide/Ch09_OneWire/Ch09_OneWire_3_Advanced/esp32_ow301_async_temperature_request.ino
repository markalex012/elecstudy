#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); unsigned long lastRequest=0;
void setup(){ Serial.begin(115200); sensors.begin(); sensors.setWaitForConversion(false); sensors.requestTemperatures(); lastRequest=millis(); }
void loop(){ if(millis()-lastRequest>800){ Serial.println(sensors.getTempCByIndex(0)); sensors.requestTemperatures(); lastRequest=millis(); } }
