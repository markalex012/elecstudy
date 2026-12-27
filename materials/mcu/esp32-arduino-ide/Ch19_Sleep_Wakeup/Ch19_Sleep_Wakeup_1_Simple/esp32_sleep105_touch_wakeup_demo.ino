void setup(){Serial.begin(115200); touchAttachInterrupt(T0, NULL, 40); esp_sleep_enable_touchpad_wakeup(); esp_deep_sleep_start();} void loop(){}
