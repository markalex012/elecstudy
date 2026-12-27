const int sensorA=34, sensorB=35;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorA, ADC_11db); analogSetPinAttenuation(sensorB, ADC_11db); }
void loop(){ int a=analogRead(sensorA), b=analogRead(sensorB); Serial.print("A="); Serial.print(a); Serial.print(" "); Serial.print(a*3.3/4095.0,2); Serial.print("V  B="); Serial.print(b); Serial.print(" "); Serial.print(b*3.3/4095.0,2); Serial.println("V"); delay(400); }
