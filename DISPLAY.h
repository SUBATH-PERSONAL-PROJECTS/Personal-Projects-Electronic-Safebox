#ifndef DISPLAY_H
#define DISPLAY_H

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>
#include <Keypad.h>

extern LiquidCrystal_I2C lcd;
extern bool correct_pin;
extern bool reset_Pressed;
extern bool incorrect_flag; 

extern char k;
extern char passcode[4];

void initialize_LCD(void);
void initialize_Keypad(void);

void update_Display(void);


#endif