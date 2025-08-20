#include <avr/io.h>-
#include <avr/pgmspace.h>
#include <avr/sleep.h>

// Define the pin you will be using
const int pin = PIN_PA6;

void setup() {
  pinMode(PIN_PA1, OUTPUT);
  pinMode(PIN_PA2, OUTPUT);
  pinMode(PIN_PA3, OUTPUT);
  pinMode(PIN_PA6, OUTPUT);
  pinMode(PIN_PA7, OUTPUT);
  sleep_enable();
}

#define PREAMBLE 300
#define SHORT 20
#define LONG 80
#define DELAY 20


void processBits(uint16_t value) {
  // Pull the pin low for 0.3 seconds before starting
  digitalWrite(pin, LOW);
  delay(300);
  digitalWrite(pin, HIGH);
  delay(300);

  for (int i = 15; i >= 0; i--) {
    digitalWrite(pin, LOW);
    bool bit = (value >> i) & 1;
    if (bit == 0) {
      delay(SHORT);
    }
    else {
      delay(LONG);
    }
   digitalWrite(pin, HIGH);
   delay(DELAY); 
  }
}

void loop() {
  uint16_t value = 0x1007;
  processBits(value);
  delay(1000);
}
