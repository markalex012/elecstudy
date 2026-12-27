const int forwardButton=13, backButton=14, stopButton=25, leftButton=26, rightButton=27;
const int in1=18, in2=19, in3=21, in4=22, enA=5, enB=23;
void setup(){
  pinMode(forwardButton, INPUT_PULLUP); pinMode(backButton, INPUT_PULLUP); pinMode(stopButton, INPUT_PULLUP); pinMode(leftButton, INPUT_PULLUP); pinMode(rightButton, INPUT_PULLUP);
  pinMode(in1, OUTPUT); pinMode(in2, OUTPUT); pinMode(in3, OUTPUT); pinMode(in4, OUTPUT); pinMode(enA, OUTPUT); pinMode(enB, OUTPUT);
  digitalWrite(enA, HIGH); digitalWrite(enB, HIGH);
}
void stopCar(){ digitalWrite(in1,LOW); digitalWrite(in2,LOW); digitalWrite(in3,LOW); digitalWrite(in4,LOW); }
void forward(){ digitalWrite(in1,HIGH); digitalWrite(in2,LOW); digitalWrite(in3,HIGH); digitalWrite(in4,LOW); }
void backward(){ digitalWrite(in1,LOW); digitalWrite(in2,HIGH); digitalWrite(in3,LOW); digitalWrite(in4,HIGH); }
void left(){ digitalWrite(in1,LOW); digitalWrite(in2,LOW); digitalWrite(in3,HIGH); digitalWrite(in4,LOW); }
void right(){ digitalWrite(in1,HIGH); digitalWrite(in2,LOW); digitalWrite(in3,LOW); digitalWrite(in4,LOW); }
void loop(){
  if(digitalRead(forwardButton)==LOW) forward();
  else if(digitalRead(backButton)==LOW) backward();
  else if(digitalRead(leftButton)==LOW) left();
  else if(digitalRead(rightButton)==LOW) right();
  else if(digitalRead(stopButton)==LOW) stopCar();
  else stopCar();
}
