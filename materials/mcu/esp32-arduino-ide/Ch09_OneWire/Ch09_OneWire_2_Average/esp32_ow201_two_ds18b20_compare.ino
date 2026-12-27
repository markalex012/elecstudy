#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); Serial.print(sensors.getTempCByIndex(0)); Serial.print(" "); Serial.println(sensors.getTempCByIndex(1)); delay(1000); }
