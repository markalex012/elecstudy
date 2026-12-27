const int sensorPin = 34, in1=18, in2=19, enA=23;
void setup(){ analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcSetup(0,1000,8); ledcAttachPin(enA,0); }
void loop(){ ledcWrite(0, map(analogRead(sensorPin), 0, 4095, 0, 255)); }
