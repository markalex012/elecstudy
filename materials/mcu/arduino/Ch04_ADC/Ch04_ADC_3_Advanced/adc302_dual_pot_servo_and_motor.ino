#include <Servo.h>

Servo myServo;
const int servoSensor = A0;
const int motorSensor = A1;
const int enA = 9;
const int in1 = 8;
const int in2 = 7;
int angle;
int speedValue;

void setup() {
  myServo.attach(10);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
}

void loop() {
  angle = map(analogRead(servoSensor), 0, 1023, 0, 180);
  speedValue = map(analogRead(motorSensor), 0, 1023, 0, 255);

  myServo.write(angle);
  analogWrite(enA, speedValue);

  Serial.print("Servo=");
  Serial.print(angle);
  Serial.print("  Motor=");
  Serial.println(speedValue);
  delay(100);
}
