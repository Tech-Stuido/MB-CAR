// Wheels lifted only. Stops after each one-second test.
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
void setup(){Serial.begin(115200);initMotors();delay(5000);Serial.println("Left");drive(120,0);delay(1000);stopMotors();delay(1000);Serial.println("Right");drive(0,120);delay(1000);stopMotors();Serial.println("Done");}
void loop(){}
