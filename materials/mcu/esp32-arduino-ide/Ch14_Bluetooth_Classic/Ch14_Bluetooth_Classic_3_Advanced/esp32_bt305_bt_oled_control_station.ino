#include <BluetoothSerial.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
BluetoothSerial SerialBT; Adafruit_SSD1306 display(128,64,&Wire,-1); String lineText="BT"; void setup(){Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); SerialBT.begin("ESP32_BT");} void loop(){if(SerialBT.available()){lineText=SerialBT.readStringUntil('
'); lineText.trim();} display.clearDisplay(); display.setTextSize(2); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.println(lineText); display.display(); delay(100);}
