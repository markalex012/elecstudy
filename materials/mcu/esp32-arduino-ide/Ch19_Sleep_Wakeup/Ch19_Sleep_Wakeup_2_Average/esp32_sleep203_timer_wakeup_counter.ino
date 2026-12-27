RTC_DATA_ATTR int wakeCount=0; void setup(){Serial.begin(115200); wakeCount++; Serial.println(wakeCount); esp_sleep_enable_timer_wakeup(2000000); esp_deep_sleep_start();} void loop(){}
