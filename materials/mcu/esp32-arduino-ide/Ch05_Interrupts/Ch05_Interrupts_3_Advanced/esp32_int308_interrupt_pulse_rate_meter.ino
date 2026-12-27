const int pulsePin=13; volatile long pulseCount=0; unsigned long lastTime=0;
void IRAM_ATTR onPulse(){ pulseCount++; }
void setup(){ Serial.begin(115200); pinMode(pulsePin,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(pulsePin), onPulse, FALLING); lastTime=millis(); }
void loop(){ if(millis()-lastTime>=1000){ noInterrupts(); long copyCount=pulseCount; pulseCount=0; interrupts(); Serial.println(copyCount); lastTime=millis(); } }
