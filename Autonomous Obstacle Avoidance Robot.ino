#include <Servo.h>
#include <NewPing.h>

// Motor pins from your working setup
const int LeftMotorForward = 5;
const int LeftMotorBackward = 4;
const int RightMotorForward = 3;
const int RightMotorBackward = 2;

// Sensor pins
#define trig_pin A3 
#define echo_pin A2 

#define maximum_distance 200
const int fullSpeed = 255; // Updated to your full speed setting
int distance = 100;

NewPing sonar(trig_pin, echo_pin, maximum_distance); 
Servo servo_motor; 

boolean goesForward = false;

void setup(){
  pinMode(RightMotorForward, OUTPUT);
  pinMode(LeftMotorForward, OUTPUT);
  pinMode(LeftMotorBackward, OUTPUT);
  pinMode(RightMotorBackward, OUTPUT);
  
  servo_motor.attach(11); 
  servo_motor.write(90);
  delay(2000); // Safety delay

  // Initial readings to prime the sensor
  distance = readPing();
  delay(100);
  distance = readPing();
}

void loop(){
  int distanceRight = 0;
  int distanceLeft = 0;
  delay(50);

  // Threshold set to 35 as per your settings
  if (distance <= 35){
    moveStop();
    delay(800);
    
    moveBackward();
    delay(500);
    moveStop();
    delay(400);
    
    distanceRight = lookRight();
    delay(500);
    distanceLeft = lookLeft();
    delay(500);

    if (distanceRight >= distanceLeft){
      turnRight();
      moveStop();
      delay(500);
    }
    else{
      turnLeft();
      moveStop();
      delay(500);
    }
  }
  else{
    moveForward(); 
  }
  distance = readPing();
}

int lookRight(){  
  servo_motor.write(10);
  delay(600);
  int d = readPing();
  servo_motor.write(90);
  return d;
}

int lookLeft(){
  servo_motor.write(170);
  delay(600);
  int d = readPing();
  servo_motor.write(90);
  return d;
}

int readPing(){
  delay(70);
  int cm = sonar.ping_cm();
  if (cm == 0){
    cm = 250;
  }
  return cm;
}

void moveStop(){
  analogWrite(LeftMotorForward, 0);
  analogWrite(LeftMotorBackward, 0);
  analogWrite(RightMotorForward, 0);
  analogWrite(RightMotorBackward, 0);
}

void moveForward(){
  goesForward = true;
  // Your specific motor direction logic
  analogWrite(LeftMotorForward, 0); 
  analogWrite(LeftMotorBackward, fullSpeed); 
  analogWrite(RightMotorForward, fullSpeed); 
  analogWrite(RightMotorBackward, 0);
}

void moveBackward(){
  goesForward = false;
  // Your specific motor direction logic
  analogWrite(LeftMotorForward, fullSpeed); 
  analogWrite(LeftMotorBackward, 0);
  analogWrite(RightMotorForward, 0);
  analogWrite(RightMotorBackward, fullSpeed);
}

void turnRight(){
  // Pivot logic from your working code
  analogWrite(LeftMotorForward, 0); 
  analogWrite(LeftMotorBackward, fullSpeed);
  analogWrite(RightMotorForward, 0); 
  analogWrite(RightMotorBackward, fullSpeed);
  delay(400); 
}

void turnLeft(){
  // Pivot logic from your working code
  analogWrite(LeftMotorForward, fullSpeed); 
  analogWrite(LeftMotorBackward, 0);
  analogWrite(RightMotorForward, fullSpeed); 
  analogWrite(RightMotorBackward, 0);
  delay(400); 
}
