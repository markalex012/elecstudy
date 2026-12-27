const int sensorPin=34, modeButton=13, ledPin=2; int modeValue=0;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(modeButton,INPUT_PULLUP); ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); }
void loop(){ if(digitalRead(modeButton)==LOW){ modeValue=(modeValue+1)%3; delay(220); } int value=analogRead(sensorPin); if(modeValue==0) ledcWrite(0,map(value,0,4095,0,255)); if(modeValue==1) ledcWrite(0,map(value,0,4095,255,0)); if(modeValue==2) ledcWrite(0, value>2000 ? 255 : 0); }
