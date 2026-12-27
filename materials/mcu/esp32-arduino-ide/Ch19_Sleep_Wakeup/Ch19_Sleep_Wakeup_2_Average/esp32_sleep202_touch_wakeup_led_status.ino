void setup(){pinMode(2,OUTPUT); digitalWrite(2,HIGH); delay(300); digitalWrite(2,LOW); touchAttachInterrupt(T0, NULL, 40); esp_sleep_enable_touchpad_wakeup(); esp_deep_sleep_start();} void loop(){}
