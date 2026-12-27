#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
class GateCallbacks: public BLECharacteristicCallbacks { void onWrite(BLECharacteristic *pCharacteristic){ String v=pCharacteristic->getValue().c_str(); if(v=="1234") digitalWrite(2,HIGH); else digitalWrite(2,LOW); } }; void setup(){pinMode(2,OUTPUT); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); BLECharacteristic *pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_WRITE); pCharacteristic->setCallbacks(new GateCallbacks()); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){}
