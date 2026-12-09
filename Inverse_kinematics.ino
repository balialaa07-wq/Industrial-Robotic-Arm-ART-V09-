#include <Ramp.h>
#include <Servo.h>
#include<math.h>

Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;

rampFloat ramp1 ;
rampFloat ramp2 ;
rampFloat rampB ;

#define servo1pin   6 //base
#define servo2pin   9 //joint 1
#define servo3pin   5 // joint 2



float L1 = 11.8;
float L2 = 23;
float Y0 = 13.5; 
float X0 = 0;
float Z0 = 0;

float x , y , z , rawx , x_abs;
float angle1 , angle2 , Bangle , alpha;
float value1 , value2 , valueB;
float currentB , current1 , current2 ;
float angOff2 = 0;



int frstCommaId , scndCommaId;

unsigned long lastRecTime;
 
const unsigned long recInterval= 15000 ; 
bool needsSecondMove , needsThirdMove , needsInitial;





void setup()  
{
  servo1.attach(servo1pin);
  servo2.attach(servo2pin);
  servo3.attach(servo3pin);

  rampB.go(90);
  ramp1.go(90);
  ramp2.go(90);

  servo1.write(90);
  servo2.write(90);
  servo3.write(90);
  
  Serial.begin(9600);
  Serial.println("START");

}

void loop()  
{

  if (Serial.available() > 0 ) 
  {
     
   lastRecTime = millis();
   needsInitial=1;

    String data = Serial.readStringUntil('\n');
      
      frstCommaId= data.indexOf(',' , 0);
      scndCommaId= data.indexOf(',' , frstCommaId +1);

     if (frstCommaId >=0 && scndCommaId>= 0) 
     {

     String a,b,c;

     a = data.substring(0, frstCommaId);
     b = data.substring(frstCommaId +1, scndCommaId);
     c = data.substring(scndCommaId +1 );        

     x = a.toFloat();
     y = b.toFloat() ;
     z = c.toFloat();

    y = y - Y0;
    rawx= x -X0;
    x_abs = abs(x)- X0;
    z = z - Z0;

    Serial.print("X: ");
    Serial.println(rawx);
    Serial.print("Y: ");
    Serial.println(y);
    Serial.print("Z: ");
    Serial.println(z);

    if(sqrt(rawx*rawx + y*y+ z*z) <= L1+L2 && sqrt(rawx*rawx + y*y + z*z) >= abs(L1-L2))
    {

    // ---- ONLY CHANGES ARE THESE 3 LINES ----
    float r = sqrt(x_abs*x_abs + z*z);  // true planar reach in X-Z

    alpha = acos((L1*L1 + L2*L2 - r*r - y*y) / (2*L1*L2));  // was x_abs*x_abs
    angle2 = 3.1415926535 - alpha;
    angle1 = atan2(y, r) + atan2((L2*sin(angle2)) , L1+L2*cos(angle2));  // was atan2(y, x_abs)

     //.....

    Bangle = atan2(z,rawx);

    value2 = alpha*(180/3.1415926535) + angOff2;  
    value1 = angle1*(180/3.1415926535) ;
    valueB = Bangle*(180/3.1415926535);
   
    value1 = constrain(value1, 0 , 180);
    value2 = constrain(value2, 0 , 175);
    valueB = constrain(valueB, 0 , 180);
   
    Serial.print("ANGLE1: ");
    Serial.println(value1);
    Serial.print("ANGLE2: ");
    Serial.println(value2);
    Serial.print("ANGLEB: ");
    Serial.println(valueB);

    rampB.go(valueB , 2000 , QUADRATIC_INOUT , ONCEFORWARD); 
    needsSecondMove = true;
  
    }
    else 
    {
     Serial.println("Error , out of reach");
    }
   }
   else
   {
    Serial.println("wrong format must be : x,y,z  ");
   }
  } 

currentB = rampB.update();
    currentB = constrain(currentB, 0 ,180);
    servo1.write(currentB);
    if (rampB.isFinished() && needsSecondMove) 
    {
      ramp1.go(value1 , 2000 , QUADRATIC_INOUT , ONCEFORWARD);
      needsSecondMove = false;
      needsThirdMove = true;
    }
       current1 = ramp1.update();
    current1 = constrain(current1, 0 ,180);
    servo2.write(180-current1);
  
    if (ramp1.isFinished() && needsThirdMove) 
    {
    ramp2.go(value2 , 2000 , QUADRATIC_INOUT , ONCEFORWARD);
    needsThirdMove = false;
    }
       current2 = ramp2.update();
    current2 = constrain(current2, 0 ,180);
    servo3.write(current2);
     
}
