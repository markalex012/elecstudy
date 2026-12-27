#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; unsigned long sampleId=0; void setup(){BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_NOTIFY); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){String msg=String("ID=")+sampleId++; pCharacteristic->setValue(msg.c_str()); delay(1000);}
