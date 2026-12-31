#include <AccelStepper.h>

const int PUL_1 = 6;
const int DIR_1 = 7;
const int BTN_L_1 = 2;
const int BTN_R_1 = 3;

const int PUL_2 = 8;
const int DIR_2 = 9;
const int BTN_L_2 = 4;
const int BTN_R_2 = 5;

AccelStepper stepper1(AccelStepper::DRIVER, PUL_1, DIR_1);
AccelStepper stepper2(AccelStepper::DRIVER, PUL_2, DIR_2);

void setup() {
  pinMode(BTN_L_1, INPUT_PULLUP);
  pinMode(BTN_R_1, INPUT_PULLUP);

  pinMode(BTN_L_2, INPUT_PULLUP);
  pinMode(BTN_R_2, INPUT_PULLUP);

  stepper1.setMaxSpeed(5000);
  stepper2.setMaxSpeed(5000);
}

void loop() {

  // Motor 1
  if (digitalRead(BTN_L_1) == LOW) {
    stepper1.setSpeed(-2500);
  }
  else if (digitalRead(BTN_R_1) == LOW) {
    stepper1.setSpeed(2500);
  }
  else {
    stepper1.setSpeed(0);
  }

  // Motor 2
  if (digitalRead(BTN_L_2) == LOW) {
    stepper2.setSpeed(-2500);
  }
  else if (digitalRead(BTN_R_2) == LOW) {
    stepper2.setSpeed(2500);
  }
  else {
    stepper2.setSpeed(0);
  }

  stepper1.runSpeed();
  stepper2.runSpeed();
}