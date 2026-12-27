void setup(){Serial.begin(115200); Serial.println("Going to sleep"); delay(500); esp_sleep_enable_timer_wakeup(2000000); esp_deep_sleep_start();} void loop(){}
