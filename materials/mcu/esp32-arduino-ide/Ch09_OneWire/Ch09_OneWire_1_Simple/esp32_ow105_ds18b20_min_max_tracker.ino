#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
float minT=1000, maxT=-1000;
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); float t=sensors.getTempCByIndex(0); if(t<minT) minT=t; if(t>maxT) maxT=t; Serial.print(t); Serial.print(" "); Serial.print(minT); Serial.print(" "); Serial.println(maxT); delay(1000); }
