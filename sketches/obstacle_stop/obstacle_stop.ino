// Experimental revision; not yet tested on the physical car.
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
void setup(){Serial.begin(115200);initMotors();initSensor();delay(5000);}
void loop(){float d=distanceCm();Serial.println(d);if(d<=25)stopMotors();else drive(SPEED,SPEED);delay(70);}
