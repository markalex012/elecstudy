const int sensorPin=34; int thresholdValue=2000;
int filteredRead(){ long sum=0; int minValue=4095,maxValue=0; for(int i=0;i<10;i++){ int v=analogRead(sensorPin); sum+=v; if(v<minValue) minValue=v; if(v>maxValue) maxValue=v; } return (sum-minValue-maxValue)/8; }
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); Serial.println("Type threshold number."); }
void loop(){ if(Serial.available()) thresholdValue=Serial.parseInt(); int value=filteredRead(); Serial.println(value > thresholdValue ? "HIGH" : "LOW"); delay(300); }
