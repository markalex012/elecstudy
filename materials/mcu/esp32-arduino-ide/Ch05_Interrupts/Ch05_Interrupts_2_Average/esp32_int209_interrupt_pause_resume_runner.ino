const int buttonPin=13, leds[]={2,4,5,18,19}; volatile bool togglePause=false; bool paused=false; int indexValue=0;
void IRAM_ATTR onPress(){ togglePause=true; }
void setup(){ pinMode(buttonPin,INPUT_PULLUP); for(int i=0;i<5;i++) pinMode(leds[i],OUTPUT); attachInterrupt(digitalPinToInterrupt(buttonPin), onPress, FALLING); }
void loop(){ if(togglePause){ togglePause=false; paused=!paused; delay(180);} if(!paused){ for(int i=0;i<5;i++) digitalWrite(leds[i], i==indexValue); indexValue=(indexValue+1)%5; delay(140);} }
