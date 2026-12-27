#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <LiquidCrystal.h>
BLECharacteristic *pCharacteristic; LiquidCrystal lcd(23,22,21,19,18,5); const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); lcd.begin(16,2); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){int v=analogRead(sensorPin); pCharacteristic->setValue(String(v).c_str()); lcd.setCursor(0,0); lcd.print("ADC "); lcd.print(v); lcd.print("    "); delay(600);}
