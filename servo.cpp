/*************************************************************************
 * servo.c
 *
 * PCA9685 servo example
 * Connect a servo to any pin. It will rotate to random angles.
 *
 *
 * This software is a devLib extension to wiringPi <http://wiringpi.com/>
 * and enables it to control the Adafruit PCA9685 16-Channel 12-bit
 * PWM/Servo Driver <http://www.adafruit.com/products/815> via I2C interface.
 *
 * Copyright (c) 2014 Reinhard Sprung
 *
 * If you have questions or improvements email me at
 * reinhard.sprung[at]gmail.com
 *
 * This software is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * The given code is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You can view the contents of the licence at <http://www.gnu.org/licenses/>.
 **************************************************************************
 */
#include <iostream>
#include "PCA9685.h"

//#include <wiringPi.h>

#include <stdlib.h>
#include <unistd.h> // sleep()

//#define PIN_BASE 300
//#define MAX_PWM (4096)
#define HERTZ (50.f)

using namespace std;

/**
 * Calculate the number of ticks the signal should be high for the required amount of time
 */
unsigned short calcTicks(float impulseMs, unsigned short hertz)
{
  float cycleMs = 1000.0f / hertz;
  return (int)(MAX_PWM * impulseMs / cycleMs + 0.5f);
}

/**
 * input is [0..1]
 * output is [min..max]
 */
float map(float input, float min, float max)
{
  return (input * max) + (1 - input) * min;
}

/**
 * input is [0..1]
 * output is [min..max]
 */
unsigned short mapi(unsigned short input, unsigned short min, unsigned short max)
{
//  return (input * max) + (1 - input) * min;
  return  min + input * ( max - min ) / MAX_PWM;
}


int main(void)
{
  cout << "PCA9685 servo example" << endl;
  cout << "Connect a servo to any pin. It will rotate to random angles" << endl;

  PCA9685 myDev( HERTZ );

  // pca9685PWMReset(fd);


  // Set servo to neutral position at 1.5 milliseconds
  // (View http://en.wikipedia.org/wiki/Servo_control#Pulse_duration)
  float millis = 1.5f;
  unsigned short tick = calcTicks(millis, HERTZ);
  myDev.setPWM( 5, tick );;
  sleep(2);


  for (;;)
  {
    // That's a hack. We need a random number < 1
    float r = rand() / ( (float) RAND_MAX );

    millis = map(r, 1, 2);
    tick = calcTicks(millis, HERTZ);
    for ( int i = 0; i < 16; i++ )
      myDev.setPWM( i, tick );
    sleep(1);
  }

  return 0;
}
