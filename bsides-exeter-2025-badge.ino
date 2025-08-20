#include <avr/io.h>-
#include <avr/pgmspace.h>
#include <EEPROM.h>
#include <tinyNeoPixel_Static.h>
#include <avr/sleep.h>

// AWAKE TIME BEFORE SLEEP
#define AWAKE_TIME_MS 900000

// PINS
#define BUTTON_PIN PIN_PA7
#define CONNECT_PIN PIN_PA2
#define LED_PWR_RAIL PIN_PA1
#define LED_DATA_PIN PIN_PA3

// NEOPIXELS
#define NUMLEDS 5
byte pixels[NUMLEDS * 3];
tinyNeoPixel strip = tinyNeoPixel(NUMLEDS, LED_DATA_PIN, NEO_GRB, pixels);

// COLOURS

#define OFF 0,0,0
#define RED 8,0,0
#define GREEN 0,8,0
#define WHITE 5,5,5
#define TEAL 0,10,10
#define BLUE 0,0,10
#define ORANGE 6,2,0
#define PINK 3,0,2
#define PURPLE 3,0,6
#define OLIVE 2,2,0
#define YELLOW 4,3,0
#define YELLOWGREEN 2,3,2

uint16_t time_pin_low(uint8_t  pin, uint16_t max_ms)
{
  // blocking for up to max_ms
  if (digitalRead(pin) == HIGH)
  {
    return(0);
  }
  delay(10); //debounce-
  uint16_t t = 10;
  while(digitalRead(pin) == LOW)
  {
    delay(5);
    t = t + 5;
    if ( t > max_ms )
      return(max_ms);
  }
  return(t);
}

uint16_t time_pin_high(uint8_t pin, uint16_t max_ms)
{
  // blocking for up to max_ms
  if (digitalRead(pin) == LOW)
  {
    return(0);
  }
  delay(10); //debounce-
  uint16_t t = 10;
  while(digitalRead(pin) == HIGH)
  {
    delay(5);
    t = t + 5;
    if ( t > max_ms )
      return(max_ms);
  }
  return(t);
}


void setAllPixels(int r, int g, int b, bool show = false)
{
  for (int i = 0; i < NUMLEDS; i++) 
  {
    strip.setPixelColor(i,r,g,b);
  }
  if(show)
    strip.show();
}
#define CODE_MAX_DOT_MS 50

uint16_t read_signal()
{
  // this function blocks
  // it reads the connect pin for 166 intervals of the max time
  // the idea is that something is pulling the connect pin to ground for either a tiny amount of time or a longer amount of time
  // and we read this into a byte
  uint16_t code = B0000000;
  uint16_t lastPulseLength;
  uint8_t pos = 0;
  // Wait for start of code
  if (time_pin_high(CONNECT_PIN, 500) > 400) {fail(); return 0; }
  while(pos < 16)
  {
    if (time_pin_high(CONNECT_PIN, 500) > 30) {fail(); return 0; } // Exit because we went high for 90ms
    lastPulseLength = time_pin_low(CONNECT_PIN, CODE_MAX_DOT_MS);
    if (lastPulseLength == 0)
    {
      setAllPixels(PINK, true);delay(5000); 
      return 0; // return null byte on error
    }
    if (lastPulseLength < CODE_MAX_DOT_MS)
    {
      // set dot as the LOW was less than a dash
      // dots are zero so nothing to set but bump the pos
      pos++;
    }
    else
    {
      // set dash
      bitSet(code, (15 - pos)); // bits in byte are 76543210, we start at 8 and move right
      pos++;
    }
    while(digitalRead(CONNECT_PIN) == LOW)
    {
      // WAIT until we're back to high before the nex read /TODOL agte this
      delay(1);
    }
  }
  return(code);
}

int police(int x)
{
  if( x % 2 == 0)
  {
    strip.setPixelColor(0,RED);
    strip.setPixelColor(1,BLUE);
    strip.setPixelColor(2,RED);
    strip.setPixelColor(3,BLUE);
    strip.setPixelColor(4,RED);
  }
  else
  {
    strip.setPixelColor(0,BLUE);
    strip.setPixelColor(1,RED);
    strip.setPixelColor(2,BLUE);
    strip.setPixelColor(3,RED);
    strip.setPixelColor(4,BLUE);
  }
  strip.show();
  return 200;
}

int fade_red(int x)
{
  int brightness;
  int i = (x + 10) % 120;
  if (i < 60) // need to fade up
    brightness = i;
  else
    brightness = 120 - i;
  setAllPixels(brightness,0,0,true);
  return 10;
}

int cydea(int x)
{
  int i = x % 6;
  int blue;
  if (i < 3) // need to fade up
    blue = i;
  else
    blue = 6 - i;
  setAllPixels(10,1,blue,true);
  return 200;
}

int chase(int x, uint8_t r,uint8_t g, uint8_t b)
{
  strip.setPixelColor((x - 1) % 5,OFF); // turn last pixel off
  strip.setPixelColor((x % 5),r,g,b); // set current pixel
  strip.show();
  return 200;
}

int rainbow_rotate(int x)
{
  strip.setPixelColor((x+5) % 6, RED);
  strip.setPixelColor((x+4) % 6,ORANGE);
  strip.setPixelColor((x+3) % 6,YELLOW);
  strip.setPixelColor((x+2) % 6,GREEN);
  strip.setPixelColor((x+1) % 6,BLUE);
  strip.setPixelColor(x % 6,PURPLE);
  strip.show();
  return 200;
}

int knightrider(int x)
{
  setAllPixels(OFF);
  if ((x % 10) < 5)
  {
    strip.setPixelColor((x % 5),RED); // set current pixel
  }
  else
  {
    strip.setPixelColor(4 - (x % 5),RED); // set current pixel
  }
  strip.show();
  return 100;
}

int pumpkin(int x)
{
  chase(x+1,2,1,0);
  chase(x,ORANGE);
  chase(x-1,2,1,0);
  return 500;
}

int xmas(int x)
{
  if(x % 2 == 0)
  {
    strip.setPixelColor(0,RED);
    strip.setPixelColor(1,RED);
    strip.setPixelColor(3,GREEN);
    strip.setPixelColor(4,YELLOW);
    strip.setPixelColor(5,GREEN);
  }
  else
  {
    strip.setPixelColor(0,GREEN);
    strip.setPixelColor(1,GREEN);
    strip.setPixelColor(3,YELLOW);
    strip.setPixelColor(4,GREEN);
    strip.setPixelColor(5,YELLOW);
  }
  strip.show();
  return 300;
}

int pink(int x)
{
  if(x % 2 == 0)
  {
    strip.setPixelColor(0,PINK);
    strip.setPixelColor(1,PINK);
    strip.setPixelColor(2,PURPLE);
    strip.setPixelColor(3,PINK);
    strip.setPixelColor(4,PURPLE);
    strip.setPixelColor(5,PURPLE);
  }
  else
  {
    strip.setPixelColor(0,PURPLE);
    strip.setPixelColor(1,PURPLE);
    strip.setPixelColor(2,PINK);
    strip.setPixelColor(3,PURPLE);
    strip.setPixelColor(4,PINK);
    strip.setPixelColor(5,PINK);
  }
  strip.show();
  return 100;
}

int fill(int x, int r, int g, int b)
{
  int step = x % 10;
  switch(step)
  {
    case 0:
      setAllPixels(OFF);
      break;
    case 1 ... 6:
      strip.setPixelColor(step - 1, r,g,b);
      break;
    default:
      break;
  }
  strip.show();
  return 100;
}



void sleep()
{
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  PORTA.PIN7CTRL = PORT_PULLUPEN_bm | PORT_ISC_LEVEL_gc; // enable pullup and interrupt on button
  PORTA.PIN2CTRL = PORT_PULLUPEN_bm | PORT_ISC_LEVEL_gc; // enable pullup and interrupt on connect pad
  digitalWrite(LED_PWR_RAIL, LOW); // turn off LED power rail
  sleep_enable();
  sleep_cpu();
  // sleep resumes here
  PORTA.PIN7CTRL = PORT_PULLUPEN_bm; // renable pullup but no interrupt on button
  PORTA.PIN2CTRL = PORT_PULLUPEN_bm; // renable pullup but no interrupt on connect pad
  digitalWrite(LED_PWR_RAIL, HIGH);  // turn on LED power rail
  setAllPixels(OFF,true);
}

ISR(PORTA_PORT_vect) {
  PORTA.INTFLAGS = PORT_INT7_bm; // Clear Pin 7 interrupt flag otherwise keep coming back here
  PORTA.INTFLAGS = PORT_INT2_bm; // Clear Pin 2 interrupt flag otherwise keep coming back here
}

uint8_t state;

void success()
{
    EEPROM.update(0, state);
    setAllPixels(0,5,0,true);
    delay(500);
}

void fail()
{
    setAllPixels(5,0,0,true);
    delay(500);
}

uint8_t check_code()
{
  // SECRET CODES
  #define SECRET1 0x7777 // Vegas
  #define SECRET2 0x5050 // POLICE
  #define SECRET3 0xCDEA // Cydea
  #define SECRET4 0x1337 // PUNK
  #define SECRET5 0x01c7 // Optimizing IT
  #define SECRET6 0xF00D // Orange Cyber
  #define SECRET7 0x1007 // CyberCX
  #define SECRET_RST 0xFF00
  #define SECRET_ALL 0x00FF
  
  // SET PIXELS TO SHOW WE ARE READIING
  setAllPixels(0,5,5,true);

  if (time_pin_low(CONNECT_PIN,2000) > 1900)
  {
    fail();
    return;
  }

  // READ INPUT
  uint16_t received_code = read_signal();
  
  // TEST FOR A MATCH
  switch(received_code)
  {
    case SECRET1:
      state = state & ~(1 << 0);  // Set the 0th bit
      success();
      return 1;
    case SECRET2:
      state = state & ~(1 << 1);  // Set the 1st bit
      success();
      return 2;
    case SECRET3:
      state = state & ~(1 << 2);  // Set the 2nd bit
      success();
      return 3;
    case SECRET4:
      state = state & ~(1 << 3);  // Set the 3rd bit
      success();
      return 4;
    case SECRET5:
      state = state & ~(1 << 4);  // Set the 4th bit
      success();
      return 5;
    case SECRET6:
      state = state & ~(1 << 5);  // Set the 5th bit
      success();
      return 6;
    case SECRET7:
      state = state & ~(1 << 6);  // Set the 5th bit
      success();
      return 7;
    case SECRET_RST:
      state = 0xFFFF;  // Clear state
      success();
      return 0;
    case SECRET_ALL:
      state = 0x0000;  // Set all bits
      success();
      return 0;
    default:
      fail();
      return 0;
  }
}

  

int vegas(int x)
{
  setAllPixels(0,0,0);
  if (x % 2)
  {
    strip.setPixelColor(0,YELLOW);
    strip.setPixelColor(2,YELLOW);
    strip.setPixelColor(4,YELLOW);
  }
  else
  {
    strip.setPixelColor(1,YELLOW);
    strip.setPixelColor(3,YELLOW);
    strip.setPixelColor(5,YELLOW);
  }
  strip.show();
  return 110;
}

int client(int x, int r, int g, int b, int i = 100, int r2 = 0, int g2 = 0, int b2 = 0)
{
  //setAllPixels(0,0,0);
  if (x % 2)
  {
    strip.setPixelColor(0,r,g,b);
    strip.setPixelColor(1,r2,g2,b2);
    strip.setPixelColor(2,r,g,b);
    strip.setPixelColor(3,r2,g2,b2);
    strip.setPixelColor(4,r,g,b);
    strip.setPixelColor(5,r2,g2,b2);
  }
  else
  {
    strip.setPixelColor(0,r2,g2,b2);
    strip.setPixelColor(1,r,g,b);
    strip.setPixelColor(2,r2,g2,b2);
    strip.setPixelColor(3,r,g,b);
    strip.setPixelColor(4,r2,g2,b2);
    strip.setPixelColor(5,r,g,b);
  }
  strip.show();
  return i;
}

int loading(int x)
{
  int i = x % 25;
  if ( i < 5 )
  {
    setAllPixels(0,0,0);
    strip.setPixelColor(i,RED);
    strip.show();
  }
  else if ( i < 9 )
  {
    setAllPixels(0,0,0);
    strip.setPixelColor(4,RED);
    strip.setPixelColor(i-5,ORANGE);
    strip.show();
  }
  else if ( i < 12 )
  {
    setAllPixels(0,0,0);
    strip.setPixelColor(4,RED);
    strip.setPixelColor(3,ORANGE);
    strip.setPixelColor(i-9,YELLOW);
    strip.show();
  }
  else if ( i < 14 )
  {
    setAllPixels(0,0,0);
    strip.setPixelColor(4,RED);
    strip.setPixelColor(3,ORANGE);
    strip.setPixelColor(2,YELLOW);
    strip.setPixelColor(i-12,GREEN);
    strip.show();
  }
  else if ( i < 15 )
  {
    setAllPixels(0,0,0);
    strip.setPixelColor(4,RED);
    strip.setPixelColor(3,ORANGE);
    strip.setPixelColor(2,YELLOW);
    strip.setPixelColor(1,GREEN);
    strip.setPixelColor(i-14,BLUE);
    strip.show();
  }
  return (100 + (i * 10));
}

int random_cycle(int n)
{
  int i = random(0,6);
  switch(i) {
   case 0:
    setAllPixels(RED,true);
    break;
   case 1:
    setAllPixels(ORANGE,true);
    break;
   case 2:
    setAllPixels(YELLOW,true);
    break;
   case 3:
    setAllPixels(GREEN,true);
    break;
   case 4:
    setAllPixels(BLUE,true);
    break;
   case 5:
    setAllPixels(PURPLE,true);
    break;
  }
  return 150;
}

int cycle(int n)
{
  int i = n % 6;
  switch(i) {
   case 0:
    setAllPixels(RED,true);
    break;
   case 1:
    setAllPixels(ORANGE,true);
    break;
   case 2:
    setAllPixels(YELLOW,true);
    break;
   case 3:
    setAllPixels(GREEN,true);
    break;
   case 4:
    setAllPixels(BLUE,true);
    break;
   case 5:
    setAllPixels(PURPLE,true);
    break;
  }
  return 200;
}

int fill_cycle(int x)
{
  int color_step = x % 60;
  switch (color_step)
  {
    case 1 ... 9:
      return fill(color_step,RED);    
    case 11 ... 19:
      return fill(color_step,ORANGE);
    case 21 ... 29:
      return fill(color_step,YELLOW);
    case 31 ... 39:
      return fill(color_step,GREEN);
    case 41 ... 49:
      return fill(color_step,BLUE);    
    case 51 ... 59:
      return fill(color_step,PURPLE);
  }
  return 0;
}

int cannons(int n)
{
  setAllPixels(OFF,false);
  if(n%2 == 0)
  {
    strip.setPixelColor(random(0,5),ORANGE);
    if(random(0,2) == 1){strip.setPixelColor(random(0,5),ORANGE);}
  }
  strip.show();
  if(n%2 == 0){ return 50;}
  return random(100,800);
}

uint8_t mode = 0;
int interval;
uint16_t button_low_time = 0;
uint32_t ms_until_sleep = AWAKE_TIME_MS;
int i = 0;

void setup()
{
  // Power save
  // http://www.technoblogy.com/show?2RA3
  // https://github.com/SpenceKonde/megaTinyCore/blob/master/megaavr/extras/PowerSave.md
  ADC0.CTRLA &= ~ADC_ENABLE_bm; // Disable ADC
  pinMode(PIN_PA6, OUTPUT); // unused but saves power

  // Pin setup
  pinMode(LED_PWR_RAIL, OUTPUT);
  pinMode(LED_DATA_PIN, OUTPUT);
  pinMode(CONNECT_PIN, INPUT_PULLUP);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  
  // Read state
  state = EEPROM.read(0);

  // Turn on LED rail and LEDs
  digitalWrite(LED_PWR_RAIL, HIGH);
  strip.begin();
}

void loop()
{
  if ((mode > 2) && (state & (1 << (mode - 3)))) 
  {
    // mode 0 is always unlocked
    // if the mode selects is not unlocked then we end up here
    // increase the mode by 1 and then return so we come back here
    mode++;
    if (mode > 16)
    {
      mode = 0;
    }
    return;
  }
  // Handle the mode and LED changes
  switch(mode)
  {
    case 0:
      interval = cannons(i);
      break;
    case 1:
      interval = client(i, GREEN, 500, WHITE); // BSIDES EXE
      break;
    case 2:
      interval = knightrider(i);
      break;
    case 3:
      interval = client(i, ORANGE, 300, OFF);
      break;
    case 4:
      interval = client(i, BLUE, 150, RED);
      break;
    case 5:
      interval = cydea(i); // Cydea
      break;
    case 6:
      interval = rainbow_rotate(i); // Punk
      break;
    case 7:
      interval = client(i, TEAL, 500, WHITE); //Optimising IT
      break;
    case 8:
      interval = client(i, ORANGE, 5, RED); // Orange cyber defense
      break;
    case 9:
      interval = client(i, 0,0,2, 200, 1,1,5); // CyberCX
      break;
    default:
      // No matching case, reset the mode to 0 and restart the loop
      mode++;
      return;
  }

  i++; //increase i by 1 so the LED sequences change

  // Each mode returns an interval until it needs us to return to it
  // We also track how long we've been running

  while (interval > 0)
  {
    delay(10);
    interval = interval - 10;
    ms_until_sleep = ms_until_sleep - 10;
    
    // Test for button press
    button_low_time = time_pin_low(BUTTON_PIN,2000);
    if (button_low_time > 300)
    {
       ms_until_sleep = AWAKE_TIME_MS; // RESET sleep timer regardless
       i = 0; // RESET i so next flashy sequence starts from beginning
       /*
       * MAIN MENU
       * NO PRESS = CONTINUE
       * SHORT PRESS = CHANGE FLASHY MODE
       * LONG PRESS = SLEEP
       */
        if (button_low_time < 1200)
        {
          mode++;
        }
        else
        {
          setAllPixels(RED,true);
          while(digitalRead(BUTTON_PIN) == LOW)
          {
            // WAIT FOR RELEASE BEFORE SLEEPING otherwise we wake back up!
            delay(5);
          }
          delay(50); //DEBOUNCE
          sleep();
        } 
        return; //quit the loop and restart
    }

    // Test for connect signal
    button_low_time = time_pin_low(CONNECT_PIN,500);
    if (button_low_time > 200)
    {
       // Something has pulled the pins to ground
       uint8_t resp = check_code();
       if (resp != 0)
       mode = resp + 2;
    }


  }
    // Test if we need to sleep
    if (ms_until_sleep < 1000) // less than a second before sleep, lets sleep now to avoid negatives
    {
      ms_until_sleep = AWAKE_TIME_MS;
      i = 0;
      sleep();
      return;
    }
}
