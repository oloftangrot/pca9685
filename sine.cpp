/*************************************************************************
 * sine.cpp
 *
 * PCA9685 servo example
 * Connect a servo to any pin. It will rotate to random angles.
 *
 *
 * and enables it to control the Adafruit PCA9685 16-Channel 12-bit
 * PWM/Servo Driver <http://www.adafruit.com/products/815> via I2C interface.
 *
 * Copyright (c) 2026 Olof Tangrot
 *
 * If you have questions or improvements email me at
 * olof.tangrot[at]gmail.com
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


#include <stdlib.h>
#include <cmath>
#include <unistd.h> // sleep()

#define HERTZ (1000.f)
#undef DEBUG

using namespace std;

const float omega = 0.005f;
const float twopi = 2 * 3.14159265f;
const unsigned int sova_us = 10000;
const unsigned short amplitude = 1500;

int main(void)
{
  cout << "PCA9685 sine example" << endl;
  cout << "Connect a load to  output 14 and 15." << endl;

  PCA9685 myDev( HERTZ );

  unsigned int t = 0;

  for (;;)
  {
#ifdef DEBUG
    cout << t << " sin: " << MAX_PWM / 2 + MAX_PWM / 2 * sin( twopi * t * omega ) ;
    cout << " cos: " << MAX_PWM / 2 + MAX_PWM / 2 * cos( twopi * t * omega ) << endl;
#endif
#if 0
    myDev.setPWM( 14, MAX_PWM / 2 + MAX_PWM / 2 * sin( twopi * t * omega ) );
    myDev.setPWM( 15, MAX_PWM / 2 + MAX_PWM / 2 * cos( twopi * t * omega ) );
#else
    myDev.setPWM( 14, MAX_PWM - amplitude + amplitude * sin( twopi * t * omega ) );
    myDev.setPWM( 15, MAX_PWM - amplitude + amplitude * cos( twopi * t * omega ) );
#endif
//    sleep(1);
    usleep( sova_us );
    t++;
  }
  return 0;
}
