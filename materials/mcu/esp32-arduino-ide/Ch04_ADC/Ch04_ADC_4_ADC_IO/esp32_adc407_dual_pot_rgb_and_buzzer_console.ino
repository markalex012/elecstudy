const int sensorA=34, sensorB=35, buzzerPin=27; const int redPin=2, greenPin=4, bluePin=5;
void setup(){ analogSetPinAttenuation(sensorA, ADC_11db); analogSetPinAttenuation(sensorB, ADC_11db); ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8); ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2); }
void loop(){ int a=analogRead(sensorA), b=analogRead(sensorB); ledcWrite(0,map(a,0,4095,0,255)); ledcWrite(1,map(b,0,4095,0,255)); ledcWrite(2,map((a+b)/2,0,4095,0,255)); tone(buzzerPin,map(b,0,4095,200,2000),90); delay(120); }
