#include <BLEDevice.h>
#include <BLEServer.h>
void setup(){BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("180A"); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){}
