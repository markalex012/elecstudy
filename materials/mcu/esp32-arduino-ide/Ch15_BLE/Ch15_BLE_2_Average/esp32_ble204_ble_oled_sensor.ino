#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
BLECharacteristic *pCharacteristic; Adafruit_SSD1306 display(128,64,&Wire,-1); const int sensorPin=34; void setup(){analogSetPinAttenuation(sensorPin, ADC_11db); Wire.begin(21,22); display.begin(SSD1306_SWITCHCAPVCC,0x3C); BLEDevice::init("ESP32_BLE"); BLEServer *pServer=BLEDevice::createServer(); BLEService *pService=pServer->createService("1234"); pCharacteristic=pService->createCharacteristic("ABCD", BLECharacteristic::PROPERTY_READ); pService->start(); BLEDevice::getAdvertising()->start();} void loop(){int v=analogRead(sensorPin); pCharacteristic->setValue(String(v).c_str()); display.clearDisplay(); display.setTextSize(2); display.setTextColor(SSD1306_WHITE); display.setCursor(0,0); display.println(v); display.display(); delay(500);}
