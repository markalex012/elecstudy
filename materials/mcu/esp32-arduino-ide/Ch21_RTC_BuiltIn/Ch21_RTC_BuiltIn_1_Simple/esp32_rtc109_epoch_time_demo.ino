#include <time.h>`nvoid setup(){Serial.begin(115200); configTime(0,0,"pool.ntp.org");}`nvoid loop(){time_t nowValue=time(nullptr); Serial.println((long)nowValue); delay(1000);}
