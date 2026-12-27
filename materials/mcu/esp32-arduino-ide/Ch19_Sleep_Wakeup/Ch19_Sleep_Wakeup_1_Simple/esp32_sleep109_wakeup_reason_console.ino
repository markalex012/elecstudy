void setup(){Serial.begin(115200); esp_sleep_wakeup_cause_t cause=esp_sleep_get_wakeup_cause(); Serial.println((int)cause);} void loop(){}
