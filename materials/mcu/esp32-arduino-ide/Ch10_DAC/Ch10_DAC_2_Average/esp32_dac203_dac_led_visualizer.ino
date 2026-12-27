const int ledPin = 2;
int value = 0;
int stepValue = 5;
void setup(){ ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); }
void loop(){ dacWrite(25, value); ledcWrite(0, value); value += stepValue; if(value<=0 || value>=255) stepValue = -stepValue; delay(30); }
