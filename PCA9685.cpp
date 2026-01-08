#include <iostream>
#include <wiringPi.h>
#include <wiringPiI2C.h>
#include "PCA9685.h"

// Module Init
PCA9685::PCA9685(const int Addr)
{
    I2C_FD = wiringPiI2CSetupInterface( "/dev/i2c-3", Addr );
    if (I2C_FD == -1)
    {
        std::cout << "Device Not Found!";
        return;
    }

    setup();
    setPWMFreq(50); // Old value 1000!
    delay(100);
}

/* Contructor that allows the device to be set up with a frequency. */
PCA9685::PCA9685(float freq, const int Addr)
{
    I2C_FD = wiringPiI2CSetupInterface( "/dev/i2c-3", Addr );
    if (I2C_FD == -1)
    {
        std::cout << "Device Not Found!";
        return;
    }

    setup();
    setPWMFreq( freq ); // Old value 1000!
    delay(100);
}

// Get Dev Status Indicator
int PCA9685::getFD()
{
    return I2C_FD;
}

// Sets PCA9685 Module Mode to Normal Mode
void PCA9685::setup()
{
    wiringPiI2CWriteReg8(I2C_FD, MODE1, 0x00); // Normal mode
    wiringPiI2CWriteReg8(I2C_FD, MODE2, 0x04); // totem pole
}

// Set the PWM Frequency
void PCA9685::setPWMFreq( unsigned short freq )
{
uint8_t prescale_val = (CLOCK_FREQ / MAX_PWM / freq) - 1;
    wiringPiI2CWriteReg8(I2C_FD, MODE1, 0x10);             // Sleep
    wiringPiI2CWriteReg8(I2C_FD, PRE_SCALE, prescale_val); // Multiplyer for PWM Freq
    wiringPiI2CWriteReg8(I2C_FD, MODE1, 0x80);             // Restart
    wiringPiI2CWriteReg8(I2C_FD, MODE2, 0x04);             // Totem Pole (Default)
}

// Set PWM Signal for a Single Channel
void PCA9685::setPWM( uint8_t pin, unsigned short val )
{
  if ( pin < 16 )
    setPWM(pin, 0, val);
}

// Set PWM Signal for a Single Channel with Specific ON Time
void PCA9685::setPWM( uint8_t pin, unsigned short on_value, unsigned short off_value )
{
  if ( pin < 16 ) {
    wiringPiI2CWriteReg8( I2C_FD, PIN0_ON_L + PIN_MULTIPLIER * pin, on_value & 0xFF );
    wiringPiI2CWriteReg8( I2C_FD, PIN0_ON_H + PIN_MULTIPLIER * pin, on_value >> 8 );
    wiringPiI2CWriteReg8( I2C_FD, PIN0_OFF_L + PIN_MULTIPLIER * pin, off_value & 0xFF );
    wiringPiI2CWriteReg8( I2C_FD, PIN0_OFF_H + PIN_MULTIPLIER * pin, off_value >> 8 );
  }
}

// Get current PWM value
unsigned short PCA9685::getPWM(uint8_t pin)
{
    unsigned short val = 0;
    val = wiringPiI2CReadReg8( I2C_FD, PIN0_OFF_H + PIN_MULTIPLIER * pin );
    val = val & 0xf;
    val <<= 8;
    val += wiringPiI2CReadReg8( I2C_FD, PIN0_OFF_L + PIN_MULTIPLIER * pin );
    return val;
}
