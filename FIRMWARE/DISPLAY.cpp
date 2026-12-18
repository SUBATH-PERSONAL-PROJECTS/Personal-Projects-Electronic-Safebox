

#include "DISPLAY.h"
#include "COOL_DOWN_TIMER.h"
#include "SCANNER.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Arduino.h>
#include <Keypad.h>
#include <string.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); // 16 x 2 LCD screen

char k;
const uint8_t ROWS = 2;
const uint8_t COLS = 3;

char hexa_keys[ROWS][COLS] = {{'1', '2', 'E'},
                              {'A', 'B', 'R'},
                            };

uint8_t rowPins[ROWS] = {2, 3};
uint8_t colPins[COLS] = {6, 7, 8};

Keypad keypad = Keypad(makeKeymap(hexa_keys), rowPins, colPins, ROWS, COLS);

#define PIN_LENGTH 4

char passcode[PIN_LENGTH] = {'A', '2', '2', '2'};
char current_passcode[PIN_LENGTH] = {};

#define LCD_FEEDBACK_DURATION 2000

bool correct_pin = false;
bool reset_Pressed = false;
bool buttonPressed = false;
bool idle = false;

bool incorrect_flag = false;

void initialize_LCD(void){
  lcd.init();
  lcd.display();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Enter PIN: ");
  delay(1000);
}
void initialize_Keypad(void){

  keypad.setDebounceTime(20);
  keypad.setHoldTime(500);
}


void update_Display(void){

  static int count_index = 0;
  static bool feedback_shown = false;
  static unsigned long prev_lcd_feedback_duration = 0;
  static unsigned long prev_key_duration = 0;
  static bool key_feedback_shown = false;

  static unsigned long prev_incorrect_flag_duration = 0;

  k = keypad.getKey(); 

  if(k != NO_KEY){

    buttonPressed = true;

    idle = !time_elapsed && !time_decrementing;

    if(idle && k == hexa_keys[0][2]){ // E
      correct_pin = (memcmp(current_passcode, passcode, PIN_LENGTH) == 0);

      incorrect_flag = (!correct_pin ? true : false);

      lcd.setCursor(0,1);
      lcd.print(correct_pin ? "SUCCESSFUL      " : "INCORRECT PIN   ");

      prev_lcd_feedback_duration = millis();
      feedback_shown = true;
      reset_Pressed = false;
    }
    else if((time_elapsed && k == hexa_keys[1][2]) || (!time_decrementing && k == hexa_keys[1][2])){ // R

      lcd.setCursor(11,0);
      lcd.print("     ");
      lcd.setCursor(0,1);
      lcd.print("                ");

      memset(current_passcode, 0, PIN_LENGTH);
      count_index = 0;
      feedback_shown = false;
      reset_Pressed = true;
      incorrect_flag = false;
      
    }

    else if((reset_Pressed && (count_index < PIN_LENGTH)) || (idle && (count_index < PIN_LENGTH))){ // PIN character
      current_passcode[count_index] = k;
      lcd.setCursor(11 + count_index, 0);
      lcd.print(k);
      count_index++;
      
    }
  }

  buttonPressed = false;

  // After 2 s, clear the message and reset the entry (runs every loop)
  if(feedback_shown && (millis() - prev_lcd_feedback_duration >= LCD_FEEDBACK_DURATION)){
    lcd.setCursor(0,1);
    lcd.print("                ");
    lcd.setCursor(11,0);
    lcd.print("     ");

    memset(current_passcode, 0, PIN_LENGTH);
    count_index = 0;
    feedback_shown = false;
    incorrect_flag = false;
  }

  if(keyDetected){
    lcd.setCursor(0, 1);
    lcd.print("SUCCESSFUL");
    prev_key_duration = millis();
    key_feedback_shown = true;
    keyDetected = false;
  }

  if(key_feedback_shown && (millis() - prev_key_duration >= LCD_FEEDBACK_DURATION)){
    lcd.setCursor(0,1);
    lcd.print("                ");
    key_feedback_shown = false;
  }

}
