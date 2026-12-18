#ifndef SERVO_H
#define SERVO_H

#include <Servo.h>

static void move_to(int);
void initialize_Actuator(void);
bool activate_Actuator(void);
bool reset_Actuator(void);
void actuator_update(void);

#endif