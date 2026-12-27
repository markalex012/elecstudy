#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; int modeValue=0; void setup(){BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){String msg=String("{\"mode\":")+modeValue++ + "}"; pCharacteristic->setValue(msg.c_str()); delay(900);}
