#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <LiquidCrystal.h>
BLECharacteristic *pCharacteristic; LiquidCrystal lcd(23,22,21,19,18,5); String lineText="BLE"; void setup(){lcd.begin(16,2); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){pCharacteristic->setValue(lineText.c_str()); lcd.setCursor(0,0); lcd.print(lineText); lcd.print("      "); delay(800);}
