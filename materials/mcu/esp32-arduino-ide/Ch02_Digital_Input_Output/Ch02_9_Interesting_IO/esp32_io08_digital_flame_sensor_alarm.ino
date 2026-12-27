const int flamePin=14, buzzerPin=27;
void setup(){ pinMode(flamePin, INPUT); pinMode(buzzerPin, OUTPUT); Serial.begin(115200); }
void loop(){ bool flame=digitalRead(flamePin)==LOW; digitalWrite(buzzerPin, flame); if(flame) Serial.println("Flame alert"); delay(150); }
