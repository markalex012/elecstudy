#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); float t=sensors.getTempCByIndex(0); Serial.print("Celsius: "); Serial.println(t); delay(1000); }
