#include <Preferences.h>
Preferences prefs; String passwordText="1234"; void setup(){Serial.begin(115200); prefs.begin("gate", false); passwordText=prefs.getString("pass", "1234");} void loop(){if(Serial.available()){String line=Serial.readStringUntil('
'); line.trim(); if(line.startsWith("SET:")){passwordText=line.substring(4); prefs.putString("pass", passwordText);} else {Serial.println(line==passwordText ? "OPEN":"DENIED");}}}
