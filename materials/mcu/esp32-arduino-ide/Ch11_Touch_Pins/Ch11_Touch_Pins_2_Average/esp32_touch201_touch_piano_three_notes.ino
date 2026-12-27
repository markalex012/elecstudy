const int buzzerPin=27; void setup(){} void loop(){if(touchRead(T0)<40) tone(buzzerPin,523,80); if(touchRead(T3)<40) tone(buzzerPin,659,80); if(touchRead(T4)<40) tone(buzzerPin,784,80); delay(90);}
