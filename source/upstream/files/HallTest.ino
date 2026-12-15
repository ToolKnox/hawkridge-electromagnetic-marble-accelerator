#define HallPin A0

void setup() {
  pinMode(HallPin, INPUT);
  pinMode(9, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(9, HIGH);
  Serial.println(analogRead(HallPin));
}
