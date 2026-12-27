#include <BLEDevice.h>
void setup(){Serial.begin(115200); BLEDevice::init("ESP32_BLE_INFO"); Serial.println("BLE started"); BLEDevice::getAdvertising()->start();} void loop(){}
