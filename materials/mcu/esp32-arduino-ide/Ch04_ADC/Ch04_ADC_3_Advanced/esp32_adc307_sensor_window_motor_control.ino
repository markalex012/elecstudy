const int sensorPin=34, in1=18, in2=19, enA=23;
void setup(){ analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); ledcSetup(0,1000,8); ledcAttachPin(enA,0); }
void loop(){ int value=analogRead(sensorPin); if(value<1200){ digitalWrite(in1,HIGH); digitalWrite(in2,LOW); ledcWrite(0,140); } else if(value>3000){ digitalWrite(in1,LOW); digitalWrite(in2,HIGH); ledcWrite(0,140); } else { ledcWrite(0,0); } }
