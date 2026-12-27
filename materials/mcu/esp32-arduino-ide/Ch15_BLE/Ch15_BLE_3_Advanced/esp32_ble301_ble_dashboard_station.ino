#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>
BLECharacteristic *pCharacteristic; int counterValue=0; const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_NOTIFY); pCharacteristic->addDescriptor(new BLE2902()); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){String msg=String("ADC:")+analogRead(sensorPin)+",CNT:"+counterValue++; pCharacteristic->setValue(msg.c_str()); pCharacteristic->notify(); delay(1000);}
