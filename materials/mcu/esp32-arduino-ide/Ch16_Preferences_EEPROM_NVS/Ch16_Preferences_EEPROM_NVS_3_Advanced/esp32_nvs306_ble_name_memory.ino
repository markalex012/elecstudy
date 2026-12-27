#include <Preferences.h>
Preferences prefs; void setup(){Serial.begin(115200); prefs.begin("ble", false); String nameText=prefs.getString("name", "ESP32_BLE"); Serial.println(nameText);} void loop(){if(Serial.available()){String v=Serial.readStringUntil('
'); v.trim(); prefs.putString("name",v);}}
