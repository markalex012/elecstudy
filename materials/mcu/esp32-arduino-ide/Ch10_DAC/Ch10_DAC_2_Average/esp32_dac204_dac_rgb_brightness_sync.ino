const int redPin=2, greenPin=4, bluePin=5;
int value = 0;
void setup(){ ledcSetup(0,5000,8); ledcSetup(1,5000,8); ledcSetup(2,5000,8); ledcAttachPin(redPin,0); ledcAttachPin(greenPin,1); ledcAttachPin(bluePin,2); }
void loop(){ dacWrite(25, value); ledcWrite(0,value); ledcWrite(1,255-value); ledcWrite(2,value/2); value = (value + 4) % 256; delay(30); }
