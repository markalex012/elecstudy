#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); for(int i=0;i<sensors.getDeviceCount();i++){ Serial.print("T"); Serial.print(i); Serial.print("="); Serial.print(sensors.getTempCByIndex(i)); Serial.print(" "); } Serial.println(); delay(1000); }
