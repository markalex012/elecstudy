const int sensorPin=34, freezeButton=13; int frozenValue=0; bool frozen=false;
void setup(){ Serial.begin(115200); analogSetPinAttenuation(sensorPin, ADC_11db); pinMode(freezeButton,INPUT_PULLUP); }
void loop(){ if(digitalRead(freezeButton)==LOW){ frozen=!frozen; if(frozen) frozenValue=analogRead(sensorPin); delay(220); } Serial.println(frozen ? frozenValue : analogRead(sensorPin)); delay(250); }
