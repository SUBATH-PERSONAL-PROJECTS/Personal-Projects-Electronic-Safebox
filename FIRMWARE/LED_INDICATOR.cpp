#include <Arduino.h>

#include "LED_INDICATOR.h"

unsigned long prev_RED_LED_time = 0;
unsigned long prev_GREEN_LED_time = 0;

#define RED_LED_BLINK_DURATION 2000
#define GREEN_LED_BLINK_DURATION 2000

// Flags used to toggle the states of the bi-directional LED to produce a blink effect.  
bool redState = false;
bool greenState = false;

void initialize_LED_Pins(void){

  // Initializes the bi-directional LED's pins

  pinMode(A1, OUTPUT);
  pinMode(A2, OUTPUT);

}
void activate_RED_LED(void){

  // Toggles the LED to flash red

  /*
  unsigned long current_RED_LED_time = millis();
  
  if(current_RED_LED_time - prev_RED_LED_time >= RED_LED_BLINK_DURATION){
    prev_RED_LED_time = current_RED_LED_time;
    redState = !redState;
  }

  if(redState){
    digitalWrite(A1, LOW);
    digitalWrite(A2, HIGH);
  }
  */

  digitalWrite(A1, LOW);
  digitalWrite(A2, HIGH);

}

void activate_GREEN_LED(void){

  // Toggles the LED to flash green

  unsigned long current_GREEN_LED_time = millis();
  if(current_GREEN_LED_time - prev_GREEN_LED_time >= GREEN_LED_BLINK_DURATION){
    prev_GREEN_LED_time = current_GREEN_LED_time;
    greenState = !greenState;

  }

  if(greenState){
    digitalWrite(A1, HIGH);
    digitalWrite(A2, LOW);
  }

}

void deactivate_LED(void){
  digitalWrite(A1, LOW);
  digitalWrite(A2, LOW);
}
