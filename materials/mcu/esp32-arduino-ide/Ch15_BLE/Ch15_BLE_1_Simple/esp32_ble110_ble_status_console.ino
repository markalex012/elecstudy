#include <BLEDevice.h>
void setup(){Serial.begin(115200); BLEDevice::init("ESP32_BLE"); BLEDevice::getAdvertising()->start();} void loop(){Serial.println("BLE advertising"); delay(1500);}
