const int sensorPin=34; int modeValue=0;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); Serial.println("Send 0 raw, 1 voltage, 2 percent"); }
void loop(){ if(Serial.available()) modeValue = Serial.parseInt(); int v=analogRead(sensorPin); if(modeValue==0) Serial.println(v); if(modeValue==1) Serial.println(v*3.3/4095.0,3); if(modeValue==2) Serial.println(map(v,0,4095,0,100)); delay(400); }
