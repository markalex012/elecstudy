#include <BluetoothSerial.h>
#include <LiquidCrystal.h>
BluetoothSerial SerialBT; LiquidCrystal lcd(23,22,21,19,18,5); void setup(){lcd.begin(16,2); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){String line=SerialBT.readStringUntil('
'); line.trim(); lcd.clear(); lcd.print(line.substring(0,16));}}
