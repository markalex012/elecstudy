#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); SerialBT.begin("ESP32_BT");} void loop(){SerialBT.print("{\"adc\":"); SerialBT.print(analogRead(sensorPin)); SerialBT.println("}"); delay(1000);}
