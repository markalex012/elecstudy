const int sensorPin=34, buzzerPin=27; const int redPin=2, greenPin=4, bluePin=5;
void setup(){ analogSetPinAttenuation(sensorPin, ADC_11db); ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8); ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2); }
void loop(){ int value=analogRead(sensorPin); ledcWrite(0,map(value,0,4095,255,0)); ledcWrite(1,map(value,0,4095,0,255)); ledcWrite(2,map(value,0,4095,120,240)); tone(buzzerPin,map(value,0,4095,200,1800),100); delay(120); }
