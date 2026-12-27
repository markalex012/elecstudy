int levelValue=0; void setup(){} void loop(){if(touchRead(T0)<40) levelValue=40; if(touchRead(T3)<40) levelValue=120; if(touchRead(T4)<40) levelValue=200; dacWrite(25,levelValue); delay(80);}
