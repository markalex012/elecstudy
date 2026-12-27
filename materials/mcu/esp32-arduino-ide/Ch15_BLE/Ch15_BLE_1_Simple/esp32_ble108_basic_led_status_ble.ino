#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; bool ledState=false; void setup(){pinMode(2,OUTPUT); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){ledState=!ledState; digitalWrite(2,ledState); pCharacteristic->setValue(ledState ? "ON":"OFF"); delay(1000);}
