#include <Arduino.h>
#include "COOL_DOWN_TIMER.h" // Uncomment if using separate header file

int downPin = 4;   // Connects to 74LS193 Pin 4 (CPD - Count Down)
int loadPin = A0;  // Connects to 74LS193 Pin 11 (PL - Parallel Load, active-low)

#define COUNT_DOWN_PERIOD   1000   // ms per full count step
#define COUNT_DOWN_DURATION 5      // number of counts
#define LOAD_DURATION       10     // ms to hold LOAD low

static unsigned long prev_count_down_time = 0;
static unsigned long prev_load_time       = 0;

static int  remaining = 0;
static bool running   = false;
static bool loading   = false;


bool time_elapsed = false;
bool time_decrementing = false;

void initialize_counter_pins(void) {
  pinMode(downPin, OUTPUT);
  pinMode(loadPin, OUTPUT);

  digitalWrite(downPin, HIGH); // Idle HIGH (74LS193 counts on LOW-to-HIGH transition)
  digitalWrite(loadPin, HIGH); // Idle HIGH (active-low load)
}

// Trigger a load: preset counter to P3 P2 P1 P0 (= 5)
void load_timer(void) {
  digitalWrite(loadPin, LOW);
  prev_load_time = millis();
  loading = true;
  time_decrementing = false;
}

// Call every pass of loop(): ends the LOAD pulse when time is up
void load_timer_update(void) {
  if (loading && (millis() - prev_load_time >= LOAD_DURATION)) {
    digitalWrite(loadPin, HIGH);
    loading = false;
    prev_count_down_time = millis(); // Start 1-second timer right after load finishes
  }
}

void start_count_down(void) {
  remaining = COUNT_DOWN_DURATION; // 5
  running = true;
  time_elapsed = false;
  load_timer();
}

// Call every pass of loop()
void count_down_update(void) {
  if (!running || loading) return; // Don't clock during a load or when stopped

  if (millis() - prev_count_down_time >= COUNT_DOWN_PERIOD) {
    prev_count_down_time = millis();

    if (remaining > 0) {
      // Generate a clean LOW-to-HIGH clock pulse on CPD
      digitalWrite(downPin, LOW);
      delayMicroseconds(5);
      digitalWrite(downPin, HIGH);
      time_elapsed = false;
      time_decrementing = true;

      remaining--;
    }

    if (remaining <= 0) {
      running = false;     // Count-down finished
      time_elapsed = true; // Signal completion
      time_decrementing = false;
    }
  }
}