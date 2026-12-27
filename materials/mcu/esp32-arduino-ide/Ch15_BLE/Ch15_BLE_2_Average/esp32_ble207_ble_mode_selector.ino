#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; int modeValue=0; void setup(){BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){pCharacteristic->setValue(String(modeValue).c_str()); delay(800);}
