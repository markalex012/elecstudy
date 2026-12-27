#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
class MyCallbacks: public BLECharacteristicCallbacks { void onWrite(BLECharacteristic *pCharacteristic){ int v=String(pCharacteristic->getValue().c_str()).toInt(); v=constrain(v,0,255); ledcWrite(0,v);} }; void setup(){ledcSetup(0,5000,8); ledcAttachPin(2,0); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); BLECharacteristic *pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_WRITE); pCharacteristic->setCallbacks(new MyCallbacks()); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){}
