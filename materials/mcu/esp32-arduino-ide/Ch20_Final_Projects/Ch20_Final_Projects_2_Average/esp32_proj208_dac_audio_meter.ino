int value=0; int step=5; void setup(){} void loop(){dacWrite(25,value); value+=step; if(value<=0||value>=255) step=-step; delay(20);}
