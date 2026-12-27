void setup(){Serial.begin(115200); pinMode(13,INPUT_PULLUP); esp_sleep_enable_ext0_wakeup(GPIO_NUM_13,0); esp_sleep_enable_timer_wakeup(5000000); esp_deep_sleep_start();} void loop(){}
