const int sensorPin=34, dirButton=13, in1=18, in2=19, enA=23; bool forward=true;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(dirButton,INPUT_PULLUP); pinMode(in1,OUTPUT); pinMode(in2,OUTPUT); ledcSetup(0,1000,8); ledcAttachPin(enA,0); }
void loop(){ if(digitalRead(dirButton)==LOW){ forward=!forward; delay(220); } digitalWrite(in1, forward); digitalWrite(in2, !forward); ledcWrite(0,map(analogRead(sensorPin),0,4095,0,255)); }
