RTC_DATA_ATTR int lastTouch=0; void setup(){Serial.begin(115200); lastTouch=touchRead(T0); Serial.println(lastTouch); esp_sleep_enable_timer_wakeup(3000000); esp_deep_sleep_start();} void loop(){}
