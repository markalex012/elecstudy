void setup(){Serial.begin(115200);} void loop(){int value=touchRead(T0); Serial.println(value<40 ? "TOUCH":"NO TOUCH"); delay(200);}
