#include <BLEDevice.h>
void setup(){BLEDevice::init("ESP32_BLE"); BLEDevice::getAdvertising()->start();} void loop(){}
