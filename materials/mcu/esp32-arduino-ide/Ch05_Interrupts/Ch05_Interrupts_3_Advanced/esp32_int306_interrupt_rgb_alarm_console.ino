const int alarmPin=13, redPin=2, greenPin=4, bluePin=5; volatile bool alarmMode=false;
void IRAM_ATTR onAlarm(){ alarmMode=!alarmMode; }
void setup(){ Serial.begin(115200); pinMode(alarmPin,INPUT_PULLUP); ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8); ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2); attachInterrupt(digitalPinToInterrupt(alarmPin), onAlarm, FALLING); }
void loop(){ if(alarmMode){ ledcWrite(0,255); ledcWrite(1,0); ledcWrite(2,0); } else { ledcWrite(0,0); ledcWrite(1,255); ledcWrite(2,0); } delay(80); }
