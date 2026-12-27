#include <OneWire.h>
#include <DallasTemperature.h>
OneWire oneWire(4); DallasTemperature sensors(&oneWire); DeviceAddress addr;
void setup(){ Serial.begin(115200); sensors.begin(); if(sensors.getAddress(addr,0)){ for(byte i=0;i<8;i++){ Serial.print(addr[i],HEX); Serial.print(" "); } Serial.println(); } }
void loop(){}
