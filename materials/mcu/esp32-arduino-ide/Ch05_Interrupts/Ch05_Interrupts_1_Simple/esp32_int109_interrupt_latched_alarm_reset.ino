const int alarmPin = 13, resetPin = 14, ledPin = 2; volatile bool latched = false;
void IRAM_ATTR onAlarm(){ latched = true; }
void setup(){ pinMode(alarmPin, INPUT_PULLUP); pinMode(resetPin, INPUT_PULLUP); pinMode(ledPin, OUTPUT); attachInterrupt(digitalPinToInterrupt(alarmPin), onAlarm, FALLING); }
void loop(){ if(digitalRead(resetPin)==LOW){ latched = false; delay(180); } digitalWrite(ledPin, latched); }
