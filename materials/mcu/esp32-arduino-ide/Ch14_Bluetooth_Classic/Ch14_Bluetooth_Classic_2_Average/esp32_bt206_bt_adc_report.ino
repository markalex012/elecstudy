#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); SerialBT.begin("ESP32_BT");} void loop(){SerialBT.println(analogRead(sensorPin)); delay(700);}
