#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); DeviceAddress addr = {0x28,0,0,0,0,0,0,0};
void setup(){ Serial.begin(115200); sensors.begin(); }
void loop(){ sensors.requestTemperatures(); Serial.println(sensors.getTempC(addr)); delay(1000); }
