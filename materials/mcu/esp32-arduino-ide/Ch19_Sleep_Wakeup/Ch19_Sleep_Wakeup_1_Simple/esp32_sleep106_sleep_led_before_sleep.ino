void setup(){pinMode(2,OUTPUT); digitalWrite(2,HIGH); delay(1000); digitalWrite(2,LOW); esp_sleep_enable_timer_wakeup(3000000); esp_deep_sleep_start();} void loop(){}
