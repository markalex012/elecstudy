const int sensorPin = 13; volatile long pulses = 0;
void IRAM_ATTR onPulse(){ pulses++; }
void setup(){ Serial.begin(115200); pinMode(sensorPin, INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(sensorPin), onPulse, FALLING); }
void loop(){ Serial.println(pulses); delay(500); }
