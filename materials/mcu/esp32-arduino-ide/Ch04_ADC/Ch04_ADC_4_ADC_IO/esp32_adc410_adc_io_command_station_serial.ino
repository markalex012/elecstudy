const int sensorPin=34, buttonPin=13, ledPin=2; int modeValue=0;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(buttonPin,INPUT_PULLUP); ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); }
void loop(){ if(digitalRead(buttonPin)==LOW){ modeValue=(modeValue+1)%3; delay(220); } int value=analogRead(sensorPin); if(Serial.available()) modeValue=Serial.parseInt(); if(modeValue==0) Serial.println(value); if(modeValue==1) ledcWrite(0,map(value,0,4095,0,255)); if(modeValue==2) Serial.println(value*3.3/4095.0,3); delay(250); }
