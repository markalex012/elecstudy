#include <SoftwareSerial.h>

SoftwareSerial gsm(10, 11);

void setup() {
  Serial.begin(9600);
  gsm.begin(9600);
  Serial.println("GSM SMS demo");

  gsm.println("AT");
  delay(1000);
  gsm.println("AT+CMGF=1");
  delay(1000);
  gsm.println("AT+CMGS=\"+1234567890\"");
  delay(1000);
  gsm.print("Hello from Arduino");
  delay(500);
  gsm.write(26);
}

void loop() {
  if (gsm.available()) {
    Serial.write(gsm.read());
  }
}
