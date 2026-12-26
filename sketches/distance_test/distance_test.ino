const int TRIG=9,ECHO=10;
void initSensor(){pinMode(TRIG,OUTPUT);digitalWrite(TRIG,LOW);pinMode(ECHO,INPUT);}
float distanceCm(){
  digitalWrite(TRIG,LOW);delayMicroseconds(2);
  digitalWrite(TRIG,HIGH);delayMicroseconds(10);digitalWrite(TRIG,LOW);
  unsigned long us=pulseIn(ECHO,HIGH,30000);
  float cm=us*0.0343/2.0;
  return (us==0 || cm<2 || cm>400)?-1:cm;
}
void setup(){Serial.begin(115200);initSensor();}
void loop(){float d=distanceCm();if(d<0) Serial.println("No valid echo");else {Serial.print("Distance cm: ");Serial.println(d);if(d<25)Serial.println("OBSTACLE DETECTED");}delay(200);}
