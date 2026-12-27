#include <OneWire.h>
#include <DallasTemperature.h>

OneWire oneWire(2);
DallasTemperature sensors(&oneWire);
DeviceAddress addr;

void setup() {
  int i;

  Serial.begin(9600);
  sensors.begin();
  Serial.println("DS18B20 addresses");

  for (i = 0; i < sensors.getDeviceCount(); i++) {
    if (sensors.getAddress(addr, i)) {
      int j;
      Serial.print("Sensor ");
      Serial.print(i);
      Serial.print(": ");
      for (j = 0; j < 8; j++) {
        if (addr[j] < 16) {
          Serial.print("0");
        }
        Serial.print(addr[j], HEX);
        Serial.print(" ");
      }
      Serial.println();
    }
  }
}

void loop() {
}
