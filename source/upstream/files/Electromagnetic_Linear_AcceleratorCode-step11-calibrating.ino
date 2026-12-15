#define Hall0Pin A0
//With no ball Hall 0 is around 366, and with a ball it decreases down to 361
int Hall0Threshold=1024;

#define Hall1Pin A1
//With magnet off, reading around 523.  With magnet on no ball, reading 544.  As ball approaches center, reading increases. With magnet on and ball in the middle, 560.  TAs ball leaves, value goes down.
#define Hall1Threshold 551

//#define Hall2Pin A7
//With magnet off, reading around 527. With magnet on, no ball, reading 551.  With magnet on and ball in center, 567.  Decreases as ball leaves
//#define Hall2Threshold 548

#define Mag1Pin 3
#define Mag2Pin 6

#define LEDPin 9

#define maxOnTime 1200//Maximum time the magnet can stay on for in milliseconds.  This is basically a safety shutoff in case the hall sensor doesn't detect the ball

bool acceleratingPhase1=false;

int HallVal0=0;
int HallVal1=0;
//int HallVal2=0;

long int lastTime=0;

void setup() {
  pinMode(Hall0Pin, INPUT);
  pinMode(Hall1Pin, INPUT);
  //pinMode(Hall2Pin, INPUT);

  pinMode(Mag1Pin, OUTPUT);
  pinMode(Mag2Pin, OUTPUT);
  pinMode(LEDPin, OUTPUT);

  digitalWrite(Mag1Pin, LOW);
  digitalWrite(Mag2Pin, LOW);
  digitalWrite(LEDPin, LOW);

  delay (300);
  unsigned long startTime=millis();
  unsigned long LEDTime=millis();
  bool LEDState=LOW;

  while(millis()-startTime<3000){
    if(millis()-LEDTime>100){
      LEDTime=millis();
      LEDState=!LEDState;
      digitalWrite(LEDPin, LEDState);
    }
    HallVal0=analogRead(Hall0Pin);
    if(HallVal0<Hall0Threshold){
      Hall0Threshold=HallVal0;
    }
  }

  digitalWrite(LEDPin, LOW);

  Hall0Threshold=Hall0Threshold-1;

  //Serial.begin(115200);
}

void loop() {

  HallVal0=analogRead(Hall0Pin);
  HallVal1=analogRead(Hall1Pin);
  //HallVal2=analogRead(Hall2Pin);
/*
  Serial.print("Hall0: ");
  Serial.print(HallVal0);
  Serial.print(", Hall1: ");
  Serial.print(HallVal1);
  Serial.print(", Hall2: ");
  Serial.print(HallVal2);
  Serial.print(", Mag 1: ");
  Serial.print(acceleratingPhase1);
  */

  if(acceleratingPhase1){
    if(HallVal1>Hall1Threshold){
      digitalWrite(Mag1Pin, LOW);
      digitalWrite(Mag2Pin, HIGH);
      lastTime=millis();
      acceleratingPhase1=false;
      delay(83);
      digitalWrite(Mag2Pin, LOW);
      digitalWrite(LEDPin, LOW);
    }else if((millis()-lastTime)>maxOnTime){
      digitalWrite(Mag1Pin, LOW);
      digitalWrite(Mag2Pin, LOW);
      digitalWrite(LEDPin, LOW);
      acceleratingPhase1=false;
    }
  }else{
    if(HallVal0<Hall0Threshold){
      digitalWrite(Mag1Pin, HIGH);
      digitalWrite(LEDPin, HIGH);
      acceleratingPhase1=true;
      lastTime=millis();
    }
  }
}
