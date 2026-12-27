#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
class MyCallbacks: public BLECharacteristicCallbacks { void onWrite(BLECharacteristic *pCharacteristic){ String value=pCharacteristic->getValue().c_str(); if(value=="1") digitalWrite(2,HIGH); if(value=="0") digitalWrite(2,LOW); } }; void setup(){pinMode(2,OUTPUT); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); BLECharacteristic *pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_WRITE); pCharacteristic->setCallbacks(new MyCallbacks()); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){}
