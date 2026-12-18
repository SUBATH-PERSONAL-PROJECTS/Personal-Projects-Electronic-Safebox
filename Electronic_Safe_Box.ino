#include <Arduino.h>

#include "LED_INDICATOR.h"
#include "COOL_DOWN_TIMER.h"
#include "DISPLAY.h"
#include "SCANNER.h"
#include "SERVO.h"


void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);

  initialize_LED_Pins();

  initialize_counter_pins();
  load_timer();            // preset the counter to 5

  initialize_LCD();

  initialize_Keypad();

  initialize_ScannerPins();

  initialize_Actuator();
  
}

void loop() {
  load_timer_update();
  count_down_update();

  update_Display();

  if(!time_elapsed && !time_decrementing){
    detect_Card();
  }

  if(time_elapsed || time_decrementing){
  activate_GREEN_LED();
  } 

  if(incorrect_flag){
    activate_RED_LED();
  } else {
    deactivate_LED();
  }

  // Correct PIN or card: open the lid and start the count-down
  if(keyDetected || correct_pin){

    //activate_GREEN_LED();
    

    if(activate_Actuator()){       // true only if the lid was closed
      Serial.println("Lid opening, timer started"); 
      start_count_down();
    } 
    correct_pin = false;           // one-shot
  }

  // Reset: only works once the timer has reached 0
  if(reset_Pressed){
    Serial.print("R pressed. time_elapsed=");
    Serial.println(time_elapsed);

    if(time_elapsed && reset_Actuator()){
      load_timer();                
      Serial.println("Lid closing");
      time_elapsed = false;
    }
    reset_Pressed = false;
    Serial.println("Reset ignored");
  }

  actuator_update();
}
