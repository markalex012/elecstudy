#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
BLECharacteristic *pCharacteristic; int stateValue=0; void setup(){BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_NOTIFY); pCharacteristic->addDescriptor(new BLE2902()); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){stateValue=(stateValue+1)%5; pCharacteristic->setValue(String(stateValue).c_str()); pCharacteristic->notify(); delay(1000);}
