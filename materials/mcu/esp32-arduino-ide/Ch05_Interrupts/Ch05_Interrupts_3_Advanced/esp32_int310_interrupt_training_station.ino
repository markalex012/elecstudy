const int buttonA=13, buttonB=14, ledPin=2; volatile bool flagA=false, flagB=false; int modeValue=0;
void IRAM_ATTR onA(){ flagA=true; } void IRAM_ATTR onB(){ flagB=true; }
void setup(){ Serial.begin(115200); pinMode(buttonA,INPUT_PULLUP); pinMode(buttonB,INPUT_PULLUP); ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); attachInterrupt(digitalPinToInterrupt(buttonA), onA, FALLING); attachInterrupt(digitalPinToInterrupt(buttonB), onB, FALLING); }
void loop(){ if(flagA){ flagA=false; modeValue=(modeValue+1)%4; delay(180);} if(flagB){ flagB=false; modeValue=0; delay(180);} ledcWrite(0, modeValue*60); Serial.println(modeValue); delay(250); }
