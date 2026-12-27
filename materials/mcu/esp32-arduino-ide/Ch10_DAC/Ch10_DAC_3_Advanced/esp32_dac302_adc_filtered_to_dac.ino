const int sensorPin=34;
void setup(){ analogSetPinAttenuation(sensorPin, ADC_11db); }
void loop(){ long sum=0; int minValue=4095,maxValue=0; for(int i=0;i<10;i++){ int v=analogRead(sensorPin); sum+=v; if(v<minValue)minValue=v; if(v>maxValue)maxValue=v; } int filtered=(sum-minValue-maxValue)/8; dacWrite(25,map(filtered,0,4095,0,255)); }
