int value = 0;
void setup(){ Serial.begin(115200); }
void loop(){ dacWrite(25,value); Serial.println(value); value=(value+8)%256; delay(120); }
