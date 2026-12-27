const int sensorPin=34, ledPin=2;
int baseline=0;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(ledPin,OUTPUT); for(int i=0;i<20;i++) baseline+=analogRead(sensorPin); baseline/=20; }
void loop(){ int value=analogRead(sensorPin); bool alarm = value > baseline + 500; digitalWrite(ledPin, alarm); Serial.println(alarm ? "ALARM" : "OK"); delay(250); }
