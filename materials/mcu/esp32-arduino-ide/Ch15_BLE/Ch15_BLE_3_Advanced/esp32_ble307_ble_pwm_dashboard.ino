#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; int pwmValue=0; void setup(){ledcSetup(0,5000,8); ledcAttachPin(2,0); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_NOTIFY); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){pwmValue=(pwmValue+20)%256; ledcWrite(0,pwmValue); pCharacteristic->setValue(String(pwmValue).c_str()); delay(700);}
