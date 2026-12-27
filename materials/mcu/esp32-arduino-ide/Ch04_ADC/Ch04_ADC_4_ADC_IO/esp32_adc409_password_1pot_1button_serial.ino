const int sensorPin=34, buttonPin=13; int password[] = {4,2,7,1}; int entered[4] = {0,0,0,0}; int indexValue=0;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(buttonPin,INPUT_PULLUP); }
void loop(){ int digitValue=map(analogRead(sensorPin),0,4095,0,9); Serial.print("Digit "); Serial.println(digitValue); if(digitalRead(buttonPin)==LOW){ entered[indexValue++]=digitValue; delay(250); if(indexValue==4){ bool ok=true; for(int i=0;i<4;i++) if(entered[i]!=password[i]) ok=false; Serial.println(ok ? "ACCESS" : "DENIED"); indexValue=0; } } delay(150); }
