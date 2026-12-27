#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; const int r=2,g=4,b=5; int colorValue=0; void setup(){pinMode(r,OUTPUT); pinMode(g,OUTPUT); pinMode(b,OUTPUT); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_NOTIFY); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){colorValue=(colorValue+1)%3; digitalWrite(r,colorValue==0); digitalWrite(g,colorValue==1); digitalWrite(b,colorValue==2); pCharacteristic->setValue(String(colorValue).c_str()); delay(1200);}
