#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
BLECharacteristic *pCharacteristic; Adafruit_SSD1306 display(128,64,&Wire,-1); int value=0; void setup(){Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_NOTIFY); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){value=(value+1)%100; pCharacteristic->setValue(String(value).c_str()); display.clearDisplay(); display.setCursor(0,0); display.setTextColor(SSD1306_WHITE); display.setTextSize(2); display.println(value); display.display(); delay(900);}
