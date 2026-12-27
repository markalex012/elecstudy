#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ float sum=0; for(int i=0;i<4;i++){ sensors.requestTemperatures(); sum+=sensors.getTempCByIndex(0); delay(150); } Serial.println(sum/4.0); delay(1000); }
