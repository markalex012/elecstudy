#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <ESP32Servo.h>
Servo myServo; class ComboCallbacks: public BLECharacteristicCallbacks { void onWrite(BLECharacteristic *pCharacteristic){ int v=String(pCharacteristic->getValue().c_str()).toInt(); myServo.write(constrain(v,0,180)); } }; void setup(){myServo.attach(13); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); BLECharacteristic *pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_WRITE); pCharacteristic->setCallbacks(new ComboCallbacks()); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){}
