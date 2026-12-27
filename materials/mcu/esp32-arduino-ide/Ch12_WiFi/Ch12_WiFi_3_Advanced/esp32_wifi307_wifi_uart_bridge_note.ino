#include <WiFi.h>
HardwareSerial DeviceSerial(2); void setup(){Serial.begin(115200); DeviceSerial.begin(9600,SERIAL_8N1,16,17); WiFi.begin("YOUR_WIFI","YOUR_PASSWORD");} void loop(){if(DeviceSerial.available()) Serial.write(DeviceSerial.read()); delay(10);}
