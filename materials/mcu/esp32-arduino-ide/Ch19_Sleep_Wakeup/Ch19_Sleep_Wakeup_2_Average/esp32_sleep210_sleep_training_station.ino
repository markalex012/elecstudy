RTC_DATA_ATTR int counterValue=0; void setup(){Serial.begin(115200); counterValue++; Serial.println(counterValue); esp_sleep_enable_timer_wakeup(2500000); esp_deep_sleep_start();} void loop(){}
