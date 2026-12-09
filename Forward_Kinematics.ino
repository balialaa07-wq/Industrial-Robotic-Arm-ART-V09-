#include <Servo.h>
#include <SoftwareSerial.h>

SoftwareSerial bluetooth(12, 13);

Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

const int CloseAngle = 90;
const int OpenAngle  = 0;
 
 
#define FORWARD  'F'
#define BACKWARD 'B'
#define LEFT     'L'
#define RIGHT    'R'
#define CIRCLE   'C'
#define CROSS    'X'
#define TRIANGLE 'T'
#define SQUARE   'S'
#define START    'A'
#define PAUSE    'P'

 
int curB = 180, curS = 90, curE = 109, curG = 90;

 
int tarB = 180, tarS = 90, tarE = 109, tarG = 90;

 
unsigned long lastUpdate = 0;
const int stepDelay = 15;

 
bool moveBaseLeft = false;
bool moveBaseRight = false;

bool moveShoulderUp = false;
bool moveShoulderDown = false;

bool moveElbowUp = false;
bool moveElbowDown = false;

void setup()
{
  Serial.begin(9600);
  bluetooth.begin(9600);

  baseServo.attach(6);
  shoulderServo.attach(9);
  elbowServo.attach(5);
  gripperServo.attach(11);

  idle();

  Serial.println("Robot Arm Ready - Continuous Control Mode");
}

 
void updateServos()
{
  if (millis() - lastUpdate >= stepDelay)
  {
    lastUpdate = millis();

    
    if (moveBaseLeft)  tarB++;
    if (moveBaseRight) tarB--;

    if (moveShoulderUp)   tarS++;
    if (moveShoulderDown) tarS--;

    if (moveElbowUp)   tarE--;
    if (moveElbowDown) tarE++;

 
    tarB = constrain(tarB, 0, 180);
    tarS = constrain(tarS, 0, 180);
    tarE = constrain(tarE, 0, 180);

 
    if (curB < tarB) curB++;
    else if (curB > tarB) curB--;
    baseServo.write(curB);

    if (curS < tarS) curS++;
    else if (curS > tarS) curS--;
    shoulderServo.write(curS);

    if (curE < tarE) curE++;
    else if (curE > tarE) curE--;
    elbowServo.write(curE);
  }
}

 
void executeCommand(char command)
{
 
  moveBaseLeft = moveBaseRight = false;
  moveShoulderUp = moveShoulderDown = false;
  moveElbowUp = moveElbowDown = false;

  switch (command)
  {
    case LEFT:
      moveBaseLeft = true;
      break;

    case RIGHT:
      moveBaseRight = true;
      break;

    case FORWARD:
      moveShoulderUp = true;
      break;

    case BACKWARD:
      moveShoulderDown = true;
      break;

    case TRIANGLE:
      moveElbowUp = true;
      break;

    case CROSS:
      moveElbowDown = true;
      break;

    case START:
      gripperServo.write(OpenAngle);
      break;

    case PAUSE:
      gripperServo.write(CloseAngle);
      break;

    default:
       
      break;
  }
}

void loop()
{
  updateServos();

  if (bluetooth.available())
  {
    char command = bluetooth.read();

    Serial.print("Command: ");
    Serial.println(command);

    executeCommand(command);
  }
}

 
void idle()
{
  Serial.println("Setting to idle...");
  tarB = 90;
  tarS = 90;
  tarE = 90;
  tarG = 90;
}