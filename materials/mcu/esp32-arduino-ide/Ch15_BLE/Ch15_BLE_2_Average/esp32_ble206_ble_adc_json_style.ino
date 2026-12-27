#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
BLECharacteristic *pCharacteristic; const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){String msg=String("{\"adc\":")+analogRead(sensorPin)+"}"; pCharacteristic->setValue(msg.c_str()); delay(600);}
