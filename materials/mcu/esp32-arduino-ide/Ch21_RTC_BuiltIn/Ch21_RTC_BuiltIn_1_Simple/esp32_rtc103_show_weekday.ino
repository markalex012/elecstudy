#include <time.h>`nvoid setup(){Serial.begin(115200); configTime(0,0,"pool.ntp.org");}`nvoid loop(){struct tm timeinfo; if(getLocalTime(&timeinfo)){Serial.println(&timeinfo,"%A");} delay(1000);}
