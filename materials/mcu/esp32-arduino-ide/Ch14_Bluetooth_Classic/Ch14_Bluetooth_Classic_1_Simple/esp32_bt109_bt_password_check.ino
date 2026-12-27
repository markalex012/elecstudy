#include <BluetoothSerial.h>
BluetoothSerial SerialBT; const String passwordText="1234"; void setup(){SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){String line=SerialBT.readStringUntil('
'); line.trim(); SerialBT.println(line==passwordText ? "OPEN":"DENIED");}}
