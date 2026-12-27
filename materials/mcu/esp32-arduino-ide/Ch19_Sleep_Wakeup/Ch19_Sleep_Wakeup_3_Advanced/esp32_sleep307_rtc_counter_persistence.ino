RTC_DATA_ATTR int value=0; void setup(){Serial.begin(115200); value+=5; Serial.println(value); esp_sleep_enable_timer_wakeup(3000000); esp_deep_sleep_start();} void loop(){}
