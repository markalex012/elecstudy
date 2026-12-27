const int startPin = 13, stopPin = 14; volatile bool started = false, stopped = false; unsigned long startTime = 0;
void IRAM_ATTR onStart(){ started = true; startTime = millis(); } void IRAM_ATTR onStop(){ stopped = true; }
void setup(){ Serial.begin(115200); pinMode(startPin, INPUT_PULLUP); pinMode(stopPin, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(startPin), onStart, FALLING); attachInterrupt(digitalPinToInterrupt(stopPin), onStop, FALLING); }
void loop(){ if(stopped && started){ stopped = false; Serial.println(millis() - startTime); delay(300);} }
