// Experimental; supervised testing only. Front sensor cannot see sides/rear.
const int PWMA=5, AIN1=2, AIN2=3, PWMB=6, BIN1=4, BIN2=7, STBY=8;
const int SPEED=130;
void stopMotors(){
  analogWrite(PWMA,0); analogWrite(PWMB,0); digitalWrite(STBY,LOW);
}
void initMotors(){
  digitalWrite(STBY,LOW);
  pinMode(STBY,OUTPUT);
  pinMode(PWMA,OUTPUT); pinMode(AIN1,OUTPUT); pinMode(AIN2,OUTPUT);
  pinMode(PWMB,OUTPUT); pinMode(BIN1,OUTPUT); pinMode(BIN2,OUTPUT);
  stopMotors();
}
// Positive speed means vehicle-forward on BOTH sides.
void drive(int l,int r){
  stopMotors();
  digitalWrite(AIN1,l>0); digitalWrite(AIN2,l<0);
  digitalWrite(BIN1,r<0); digitalWrite(BIN2,r>0); // mirrored right motor
  digitalWrite(STBY,HIGH);
  analogWrite(PWMA,constrain(abs(l),0,255));
  analogWrite(PWMB,constrain(abs(r),0,255));
}
const int TRIG=9,ECHO=10;
void initSensor(){pinMode(TRIG,OUTPUT);digitalWrite(TRIG,LOW);pinMode(ECHO,INPUT);}
float distanceCm(){
  digitalWrite(TRIG,LOW);delayMicroseconds(2);
  digitalWrite(TRIG,HIGH);delayMicroseconds(10);digitalWrite(TRIG,LOW);
  unsigned long us=pulseIn(ECHO,HIGH,30000);
  float cm=us*0.0343/2.0;
  return (us==0 || cm<2 || cm>400)?-1:cm;
}
const int TURN_SPEED=130,SCAN_TIME=350,SAFE_DISTANCE=25;
bool halted=false;
float scan(){float best=400;for(int i=0;i<3;i++){float d=distanceCm();if(d<0)return -1;if(d<best)best=d;delay(70);}return best;}
void turn(int direction,int ms){drive(direction*TURN_SPEED,-direction*TURN_SPEED);delay(ms);stopMotors();delay(200);}
void setup(){Serial.begin(115200);initMotors();initSensor();delay(5000);}
void loop(){
  if(halted){stopMotors();return;}
  float d=distanceCm();
  if(d<0){stopMotors();delay(100);return;}
  if(d>SAFE_DISTANCE){drive(SPEED,SPEED);delay(70);return;}
  stopMotors();delay(200);
  if(d<10){halted=true;return;} // too close to attempt a blind pivot
  turn(-1,SCAN_TIME);float l=scan();
  if(l<0){halted=true;return;}
  turn(1,SCAN_TIME*2);float r=scan();
  if(r<0){halted=true;return;}
  Serial.print("Left: ");Serial.println(l);Serial.print("Right: ");Serial.println(r);
  if(l>SAFE_DISTANCE && l>r){turn(-1,SCAN_TIME*2);}
  else if(r<=SAFE_DISTANCE){halted=true;stopMotors();}
  // Next iteration rechecks the front before driving.
}
