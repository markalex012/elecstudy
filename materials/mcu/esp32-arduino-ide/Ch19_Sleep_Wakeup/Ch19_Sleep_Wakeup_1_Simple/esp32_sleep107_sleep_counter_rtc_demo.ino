RTC_DATA_ATTR int bootCount=0; void setup(){Serial.begin(115200); bootCount++; Serial.println(bootCount); esp_sleep_enable_timer_wakeup(3000000); esp_deep_sleep_start();} void loop(){}
