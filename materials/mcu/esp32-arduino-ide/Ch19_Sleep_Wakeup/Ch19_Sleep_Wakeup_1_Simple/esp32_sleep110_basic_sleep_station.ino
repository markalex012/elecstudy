void setup(){Serial.begin(115200); Serial.println("Station sleep demo"); esp_sleep_enable_timer_wakeup(4000000); esp_deep_sleep_start();} void loop(){}
