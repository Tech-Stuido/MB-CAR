// MB-CAR Final autonomous candidate. Arduino Uno, TB6612FNG, HC-SR04.
// Supervised testing only. Fixed front sensor cannot see sides or rear.
const int PWMA=5, AIN1=2, AIN2=3, PWMB=6, BIN1=4, BIN2=7, STBY=8;
const int TRIG=9, ECHO=10;
const int SPEED=130, TURN_SPEED=130;
const int SAFE_CM=30, PIVOT_MIN_CM=12, TIE_CM=3;
const int SCAN_MS=250;
const int SETTLE_MS=80;
unsigned long lastPing=0;
bool pinged=false;
bool halted=false;

void stopMotors(){
  analogWrite(PWMA,0); analogWrite(PWMB,0);
  digitalWrite(STBY,LOW);
}
void drive(int l,int r){
  digitalWrite(AIN1,l>0); digitalWrite(AIN2,l<0);
  digitalWrite(BIN1,r<0); digitalWrite(BIN2,r>0);
  digitalWrite(STBY,HIGH);
  analogWrite(PWMA,constrain(abs(l),0,255));
  analogWrite(PWMB,constrain(abs(r),0,255));
}
float distanceCm(){
  // Maintain at least 60 ms between ultrasonic triggers.
  if(pinged){while(millis()-lastPing<60) delay(1);}
  lastPing=millis(); pinged=true;
  digitalWrite(TRIG,LOW); delayMicroseconds(2);
  digitalWrite(TRIG,HIGH); delayMicroseconds(10);
  digitalWrite(TRIG,LOW);
  unsigned long us=pulseIn(ECHO,HIGH,25000);
  float cm=us*0.0343/2.0;
  return (us==0 || cm<2 || cm>400) ? -1 : cm;
}
float scan(){
  float smallest=400;
  for(int i=0;i<2;i++){
    float d=distanceCm();
    if(d<0)return -1;
    if(d<smallest)smallest=d;
  }
  return smallest;
}
void pivot(int direction,int ms){
  drive(direction*TURN_SPEED,-direction*TURN_SPEED);
  delay(ms);
  stopMotors();
  delay(SETTLE_MS);
}
void halt(){
  stopMotors(); halted=true;
  Serial.println("STOP - reset after checking surroundings");
}
void setup(){
  Serial.begin(115200);
  digitalWrite(STBY,LOW); pinMode(STBY,OUTPUT);
  pinMode(PWMA,OUTPUT); pinMode(AIN1,OUTPUT); pinMode(AIN2,OUTPUT);
  pinMode(PWMB,OUTPUT); pinMode(BIN1,OUTPUT); pinMode(BIN2,OUTPUT);
  pinMode(TRIG,OUTPUT); digitalWrite(TRIG,LOW); pinMode(ECHO,INPUT);
  stopMotors();
  randomSeed(analogRead(A0)^micros());
  delay(5000);
}
void loop(){
  if(halted){stopMotors();delay(100);return;}
  float front=distanceCm();
  if(front<0){halt();return;}
  if(front>SAFE_CM){drive(SPEED,SPEED);return;}
  stopMotors();delay(SETTLE_MS);
  if(front<PIVOT_MIN_CM){halt();return;}
  pivot(-1,SCAN_MS);
  float l=scan();
  if(l<0){halt();return;}
  pivot(1,SCAN_MS*2);
  float r=scan();
  if(r<0){halt();return;}
  Serial.print("Left: ");Serial.println(l);
  Serial.print("Right: ");Serial.println(r);
  bool leftClear=l>SAFE_CM, rightClear=r>SAFE_CM;
  if(!leftClear && !rightClear){halt();return;}
  bool chooseLeft=leftClear && (!rightClear ||
    (fabs(l-r)<=TIE_CM ? random(2)==0 : l>r));
  if(chooseLeft){Serial.println("LEFT");pivot(-1,SCAN_MS*2);}
  else Serial.println("RIGHT");
  float check=scan();
  if(check<=SAFE_CM){halt();return;}
  drive(SPEED,SPEED);
  
}
