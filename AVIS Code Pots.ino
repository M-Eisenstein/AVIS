#include <AccelStepper.h>

// Motor 1
#define PUL1 6
#define DIR1 7
#define POT1 A0

// Motor 2
#define PUL2 3
#define DIR2 4
#define POT2 A1

// Motor 3
#define PUL3 5
#define DIR3 6
#define POT3 A2

// Motor 4
#define PUL4 7
#define DIR4 8
#define POT4 A3

// Motor 5
#define PUL5 9
#define DIR5 10
#define POT5 A4

#define StopSwitch 11



AccelStepper stepper1(AccelStepper::DRIVER, PUL1, DIR1);
AccelStepper stepper2(AccelStepper::DRIVER, PUL2, DIR2);
AccelStepper stepper3(AccelStepper::DRIVER, PUL3, DIR3);
AccelStepper stepper4(AccelStepper::DRIVER, PUL4, DIR4);
AccelStepper stepper5(AccelStepper::DRIVER, PUL5, DIR5);

int potOffset1 = 0;
int potOffset2 = 0;
int potOffset3 = 0;
int potOffset4 = 0;
int potOffset5 = 0;

int center = 512;
int deadzone = 20;



void setup() {
  stepper1.setMaxSpeed(10000);
  stepper2.setMaxSpeed(10000);
  stepper3.setMaxSpeed(10000);
  stepper4.setMaxSpeed(10000);
  stepper5.setMaxSpeed(10000);
  pinMode(StopSwitch, INPUT_PULLUP);

  potOffset1 = analogRead(POT1) - center;
  potOffset2 = analogRead(POT2) - center;
  potOffset3 = analogRead(POT3) - center;
  potOffset4 = analogRead(POT4) - center;
  potOffset5 = analogRead(POT5) - center;
}

void loop() {
  if (digitalRead(StopSwitch) == LOW) {
    potOffset1 = analogRead(POT1) - center;
    potOffset2 = analogRead(POT2) - center;
    potOffset3 = analogRead(POT3) - center;
    potOffset4 = analogRead(POT4) - center;
    potOffset5 = analogRead(POT5) - center;

    stepper1.setSpeed(0);
    stepper2.setSpeed(0);
    stepper3.setSpeed(0);
    stepper4.setSpeed(0);
    stepper5.setSpeed(0);
  } else {
    
    runPots();
  }
}


void runPots() {
  int pot1 = analogRead(POT1) - potOffset1;
  int pot2 = analogRead(POT2) - potOffset2;
  int pot3 = analogRead(POT3) - potOffset3;
  int pot4 = analogRead(POT4) - potOffset4;
  int pot5 = analogRead(POT5) - potOffset5;




  pot1 = constrain(pot1, 0, 1023);
  pot2 = constrain(pot2, 0, 1023);
  pot3 = constrain(pot3, 0, 1023);
  pot4 = constrain(pot4, 0, 1023);
  pot5 = constrain(pot5, 0, 1023);

  float speed1 = 0;
  float speed2 = 0;
  float speed3 = 0;
  float speed4 = 0;
  float speed5 = 0;

  if (abs(pot1 - center) > deadzone) {
    speed1 = map(pot1, 0, 1023, -10000, 10000);
  }
  if (abs(pot2 - center) > deadzone) {
    speed2 = map(pot2, 0, 1023, -10000, 10000);
  }
  if (abs(pot3 - center) > deadzone) {
    speed3 = map(pot3, 0, 1023, -10000, 10000);
  }
  if (abs(pot4 - center) > deadzone) {
    speed4 = map(pot4, 0, 1023, -10000, 10000);
  }
  if (abs(pot5 - center) > deadzone) {
    speed5 = map(pot5, 0, 1023, -10000, 10000);
  }

  stepper1.setSpeed(speed1);
  stepper2.setSpeed(speed2);
  stepper3.setSpeed(speed3);
  stepper4.setSpeed(speed4);
  stepper5.setSpeed(speed5);

  stepper1.runSpeed();
  stepper2.runSpeed();
  stepper3.runSpeed();
  stepper4.runSpeed();
  stepper5.runSpeed();
}