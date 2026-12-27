#include <SPI.h>
#include <SD.h>

const int csSd = 10;
const int csAdc = 9;

int readMCP3008(int channel) {
  digitalWrite(csAdc, LOW);
  SPI.transfer(0x01);
  int highByte = SPI.transfer((0x08 | channel) << 4);
  int lowByte = SPI.transfer(0x00);
  digitalWrite(csAdc, HIGH);
  return ((highByte & 0x03) << 8) | lowByte;
}

void setup() {
  pinMode(csAdc, OUTPUT);
  digitalWrite(csAdc, HIGH);
  SPI.begin();
  Serial.begin(9600);

  if (SD.begin(csSd)) {
    File logFile = SD.open("adc.csv", FILE_WRITE);
    if (logFile) {
      logFile.println("Sample,Value");
      logFile.close();
      Serial.println("SD log file prepared");
    }
  }
}

void loop() {
  static int sample = 0;
  int value = readMCP3008(0);

  File logFile = SD.open("adc.csv", FILE_WRITE);
  if (logFile) {
    logFile.print(sample);
    logFile.print(",");
    logFile.println(value);
    logFile.close();
  }

  Serial.print("Logged sample ");
  Serial.print(sample);
  Serial.print(" value ");
  Serial.println(value);
  sample++;
  delay(1000);
}
