#define MagPin 3
#define HallPin A1

long int lastTime=0;
bool on=false;

void setup() {
  pinMode(MagPin, OUTPUT);
  pinMode(HallPin, INPUT);

  digitalWrite(MagPin, LOW);

  Serial.begin(9600);
}

void loop() {
  Serial.println(analogRead(HallPin));
  if(on){
    if(millis()-lastTime>3500){//on duration=1500
      digitalWrite(MagPin, LOW);
      on=false;
      lastTime=millis();
    }
  }else{
    if(millis()-lastTime>20000){//off duration=15000
      digitalWrite(MagPin, HIGH);
      on=true;
      lastTime=millis();
    }
  }
}
