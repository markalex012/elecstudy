const int buttonPin = 2;
const int enA = 9;
const int in1 = 8;
const int in2 = 7;
volatile int running = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  Serial.begin(9600);
  attachInterrupt(digitalPinToInterrupt(buttonPin), toggleMotor, FALLING);
  Serial.println("Press interrupt button to start or stop motor.");
}

void loop() {
  if (running == 1) {
    analogWrite(enA, 180);
  } else {
    analogWrite(enA, 0);
  }

  Serial.print("Motor running = ");
  Serial.println(running);
  delay(500);
}

void toggleMotor() {
  running = !running;
}
