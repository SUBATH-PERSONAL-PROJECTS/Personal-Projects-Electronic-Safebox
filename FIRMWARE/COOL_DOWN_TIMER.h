#ifndef COOL_DOWN_TIMER
#define COOL_DOWN_TIMER

extern int downPin;
extern int loadPin;
extern bool time_elapsed;
extern bool time_decrementing;

void initialize_counter_pins(void);
void start_count_down(void);
void count_down_update(void);
void load_timer(void);
void load_timer_update(void);  

#endif