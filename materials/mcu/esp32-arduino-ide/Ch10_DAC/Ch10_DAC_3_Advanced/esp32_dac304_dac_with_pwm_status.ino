const int ledPin=2;
int value=0;
void setup(){ ledcSetup(0,5000,8); ledcAttachPin(ledPin,0); }
void loop(){ dacWrite(25,value); ledcWrite(0,value); value=(value+5)%256; delay(30); }
