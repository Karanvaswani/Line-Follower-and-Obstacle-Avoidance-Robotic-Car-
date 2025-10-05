#include <Servo.h>
#include <AFMotor.h>
#include <NewPing.h>

// Ultrasonic Sensor Initialization
#define trigger A2
#define echo A3
#define max_distance 50

// IR Sensor Initialization
#define L_S A1
#define R_S A0

// DC MOTOR Initialization
#define MAX_SPEED 200
#define MAX_SPEED_OFFSET 20

Servo servo;

NewPing sonar(trigger, echo, max_distance);

AF_DCMotor motor1(1, MOTOR12_1KHZ);
AF_DCMotor motor2(2, MOTOR12_1KHZ);
AF_DCMotor motor3(3, MOTOR34_1KHZ);
AF_DCMotor motor4(4, MOTOR34_1KHZ);


int distance = 0;
int leftDistance;
int rightDistance;
boolean object;

void setup() {
  Serial.begin(9600);
  pinMode(R_S, INPUT);
  pinMode(L_S, INPUT);
  servo.attach(10);
  servo.write(90);
  
//  set speed of all motors   
  motor1.setSpeed(125);  
  motor2.setSpeed(125);
  motor3.setSpeed(125);
  motor4.setSpeed(125);
}

void loop() 
{
  if (digitalRead(L_S) == 0 && digitalRead(R_S) == 0 ) 
  {  objectAvoid();
     moveForward(); // Move forward
   }
  if (digitalRead(L_S) == 0 && digitalRead(R_S) == 1 ) 
  {  objectAvoid();
     Serial.println("TL");  // Turn Left
     moveLeft();
  }
  if (digitalRead(L_S) == 1 && digitalRead(R_S) == 0 )
  {
    objectAvoid();
    Serial.println("TR");  // Turn Right
    moveRight();
  }
  
  if (digitalRead(R_S) == 1 && digitalRead(L_S) == 1 )
  {
    Stop(); // Stop!
  }
}

void objectAvoid() {
  distance = getDistance();
  if (distance <= 15) //Stop
    {
      Stop();
      Serial.println("Stop");

      lookLeft();
      lookRight();
      delay(100);  
    
  if (rightDistance <= leftDistance)  // Left
    { 
      object = true;
      turn();
      Serial.println("moveLeft");
    }
  else  //right 
    {
      object = false;
      turn();
      Serial.println("moveRight");
    }
    delay(100);
    }
  else 
    {  //forword
      Serial.println("moveforword");
      moveForward();
    }
}
  int getDistance() {
  delay(50);
  int cm = sonar.ping_cm();
  if (cm == 0) {
    cm = 100;
  }
  return cm;
}
int lookLeft () {
  //lock left
  servo.write(175);
  delay(500);
  leftDistance = getDistance();
  delay(100);
  servo.write(115);
  Serial.print("Left:");
  Serial.print(leftDistance);
  return leftDistance;
  delay(100);
}

int lookRight() {
  //lock right
  servo.write(170);
  delay(500);
  rightDistance = getDistance();
  delay(100);
  servo.write(115);
  Serial.print("Right:");
  Serial.println(rightDistance);
  return rightDistance;
  delay(100);
}

void Stop() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}
void moveForward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}
void moveBackward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}
void turn() {
  if (object == false) {
   Serial.println("turn Right");
    moveLeft();
    delay(700);
    moveForward();
    delay(800);
    moveRight();
    delay(900);
    if (digitalRead(R_S) == 1) {
      loop();
    } else {
      moveForward();
    }
  }
  else {
    Serial.println("turn left");
    moveRight();
    delay(700);
    moveForward();
    delay(800);
    moveLeft();
    delay(900);
    if (digitalRead(L_S) == 1) {
      loop();
    } else {
      moveForward();
    }
  }
}
void moveRight() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);  
}
void moveLeft() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}


