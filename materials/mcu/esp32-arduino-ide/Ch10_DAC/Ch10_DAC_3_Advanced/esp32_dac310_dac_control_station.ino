int modeValue=0, levelValue=128;
void setup(){ Serial.begin(115200); }
void loop(){ if(Serial.available()){ String cmd=Serial.readStringUntil('\n'); cmd.trim(); if(cmd.startsWith("LEVEL:")) levelValue=constrain(cmd.substring(6).toInt(),0,255); if(cmd.startsWith("MODE:")) modeValue=constrain(cmd.substring(5).toInt(),0,3); }
  if(modeValue==0) dacWrite(25, levelValue);
  if(modeValue==1){ for(int i=0;i<levelValue;i++){ dacWrite(25,i); delayMicroseconds(800);} }
  if(modeValue==2){ dacWrite(25,255); delay(80); dacWrite(25,0); delay(80); }
  if(modeValue==3){ dacWrite(25, levelValue); dacWrite(26, 255-levelValue); delay(60); }
}
