/* Balloony Hack
 * 
 */

#include <Arduino.h>
#include <L298N.h>
#include "RotaryEncoder.h"

// state variables
long rand_delay;
long rand_speed;
const uint16_t MIN_SPEED = 32;
const uint16_t MAX_SPEED = 255;
const uint16_t MIN_DELAY = 500;
const uint16_t MAX_DELAY = 4000;

// Motor definition
const unsigned int MOT = 3;  // pin
int motor_speed = 128;       //pwm

// Rotary Encoder
const unsigned int DT = 10;
const unsigned int CLK = 11;
const unsigned int SW = 12;
int counter = MAX_SPEED;
void EncoderChanged();
RotaryEncoder encoder(&EncoderChanged, DT, CLK, SW);
void EncoderChanged() {
  const unsigned int state = encoder.GetState();
  if (state & DIR_CW) { 
    counter++;
  }
  if (state & DIR_CCW) { 
    counter--;    
  }
} 



void setup()
{
  Serial.begin(115200);
  while (!Serial) {}
  Serial.println("BALLOONY HACK");
  
  pinMode(MOT, OUTPUT);
  analogWrite(MOT, motor_speed);
}

void loop()
{
  if (counter < MIN_SPEED) {
    counter = MIN_SPEED;
  }
  if (counter > MAX_SPEED) {
    counter = MAX_SPEED;
  }
  motor_speed = counter;

  rand_speed = random(MIN_SPEED, motor_speed);
  rand_delay = random(MIN_DELAY, MAX_DELAY);

  // Change motor speed on random inverval
  Serial.print("Setting SPEED to ");
  Serial.println(rand_speed);
  Serial.print("Setting DELAY to ");
  Serial.println(rand_delay);

  analogWrite(MOT, rand_speed);
  delay(rand_delay);
}