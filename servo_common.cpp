/*************************************************************************
 * servo_common.cpp
 *
 * Common support routines for handling servo output,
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

/**
 * Calculate the number of ticks the signal should be high for the required amount of time
 */
unsigned short calcTicks(float pulseWidth_ms, unsigned short frequency_Hz, unsigned short maxPWM )
{
  float periodTime_ms = 1000.0f / frequency_Hz;
  return (int) ( maxPWM * pulseWidth_ms / periodTime_ms + 0.5f );
}

/**
 * Map float input to a range given as float.
 *
 * input is [0..1]
 * output is [min..max]
 */
float mapftof(float input, float min, float max)
{
  return min + input * ( max - min );
}

/**
 * Map float input to a range given as unsigned integers.
 *
 * input is [0..1]
 * output is [min..max]
 */
unsigned short mapftoi(float input, unsigned short min, unsigned short max)
{
  return  min + input * ( max - min );
}

/**
 * Map unsigned char input to a range given as unsigned integers.
 *
 * input is [0..255]
 * output is [min..max]
 */
unsigned short mapctoi(unsigned char input, unsigned short min, unsigned short max)
{
  return  min + input * ( max - min ) / 255;
}

