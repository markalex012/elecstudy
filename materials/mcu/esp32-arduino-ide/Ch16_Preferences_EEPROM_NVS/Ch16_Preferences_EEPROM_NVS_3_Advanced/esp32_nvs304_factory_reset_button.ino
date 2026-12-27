#include <Preferences.h>
Preferences prefs; const int buttonPin=13; void setup(){pinMode(buttonPin,INPUT_PULLUP); prefs.begin("demo", false);} void loop(){if(digitalRead(buttonPin)==LOW){prefs.clear(); delay(300);}}
