void setup(){Serial.begin(115200); esp_sleep_enable_timer_wakeup(5000000); esp_deep_sleep_start();} void loop(){}
