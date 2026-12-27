const int sensorA = 34, sensorB = 35; const int ledA=2, ledB=4;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorA, ADC_11db); analogSetPinAttenuation(sensorB, ADC_11db); pinMode(ledA,OUTPUT); pinMode(ledB,OUTPUT); }
void loop(){ int a=analogRead(sensorA), b=analogRead(sensorB); digitalWrite(ledA, a>b); digitalWrite(ledB, b>a); Serial.print(a); Serial.print(" "); Serial.println(b); delay(250); }
