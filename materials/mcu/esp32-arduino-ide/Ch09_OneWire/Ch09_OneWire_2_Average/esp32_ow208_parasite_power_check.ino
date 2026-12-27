#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire);
void setup(){ Serial.begin(115200); sensors.begin(); Serial.println(sensors.isParasitePowerMode() ? "Parasite" : "Normal power"); }
void loop(){}
