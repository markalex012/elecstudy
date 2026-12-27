const int adcPin=34, buttonPin=13; volatile bool freezeFlag=false; int frozenValue=0;
void IRAM_ATTR onPress(){ freezeFlag=true; }
void setup(){ Serial.begin(115200); analogSetPinAttenuation(adcPin, ADC_11db); pinMode(buttonPin,INPUT_PULLUP); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(freezeFlag){ freezeFlag=false; frozenValue=analogRead(adcPin); Serial.println(frozenValue); delay(180);} }
