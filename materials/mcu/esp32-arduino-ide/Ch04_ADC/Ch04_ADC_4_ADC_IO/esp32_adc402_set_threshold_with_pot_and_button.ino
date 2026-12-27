const int sensorPin=34, setButton=13, ledPin=2; int thresholdValue=2000;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(setButton,INPUT_PULLUP); pinMode(ledPin,OUTPUT); }
void loop(){ int value=analogRead(sensorPin); if(digitalRead(setButton)==LOW){ thresholdValue=value; Serial.println(thresholdValue); delay(250); } digitalWrite(ledPin, value>thresholdValue); }
