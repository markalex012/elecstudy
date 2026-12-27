#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); unsigned long sampleId=0;
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); Serial.print("ID="); Serial.print(sampleId++); Serial.print(",TEMP="); Serial.println(sensors.getTempCByIndex(0)); delay(1000); }
