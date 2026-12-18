#include <Arduino.h>
#include <Servo.h>
#include "SERVO.h"

#define SERVO_PIN 5
#define SERVO_MOVE_TIME 800        // ms to let the servo reach its position

Servo myServo;

static bool moving = false;
static bool lid_open = false;
static unsigned long move_start = 0;

static void move_to(int angle){
  if(!myServo.attached()) myServo.attach(SERVO_PIN);
  myServo.write(angle);
  move_start = millis();
  moving = true;
}

void initialize_Actuator(void){
  move_to(0);                      // start closed
}

bool activate_Actuator(void){      // open the lid
  if(lid_open) return false;       // already open, do nothing
  lid_open = true;
  move_to(0);
  return true;
}

bool reset_Actuator(void){         // close the lid
  if(!lid_open) return false;      // already closed, do nothing
  lid_open = false;
  move_to(180);
  return true;
}

void actuator_update(void){        // call every loop
  if(moving && millis() - move_start >= SERVO_MOVE_TIME){
    myServo.detach();              // stops jitter and saves power
    moving = false;
  }
}