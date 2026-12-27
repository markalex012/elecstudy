const int irPin=14, redLed=2, greenLed=4;
void setup(){ pinMode(irPin, INPUT); pinMode(redLed, OUTPUT); pinMode(greenLed, OUTPUT); }
void loop(){ bool nearObject=digitalRead(irPin)==LOW; digitalWrite(redLed, nearObject); digitalWrite(greenLed, !nearObject); }
