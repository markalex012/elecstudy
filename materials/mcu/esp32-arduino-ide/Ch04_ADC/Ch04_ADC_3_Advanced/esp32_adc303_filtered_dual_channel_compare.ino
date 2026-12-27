const int sensorA=34, sensorB=35;
int readFiltered(int pin){ long sum=0; int minValue=4095,maxValue=0; for(int i=0;i<10;i++){ int v=analogRead(pin); sum+=v; if(v<minValue) minValue=v; if(v>maxValue) maxValue=v; } return (sum-minValue-maxValue)/8; }
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorA, ADC_11db); analogSetPinAttenuation(sensorB, ADC_11db); }
void loop(){ int a=readFiltered(sensorA), b=readFiltered(sensorB); Serial.print("A="); Serial.print(a); Serial.print(" B="); Serial.println(b); delay(250); }
