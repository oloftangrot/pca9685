all: trial1 servo servo_sweep servo_cmd sine

trial1: trial1.cpp PCA9685.cpp
	g++ -o trial1 trial1.cpp PCA9685.cpp -lwiringPi

sine: sine.cpp PCA9685.cpp
	g++ -o sine sine.cpp PCA9685.cpp -lwiringPi

servo: servo.cpp PCA9685.cpp
	g++ -o servo servo.cpp PCA9685.cpp -lwiringPi

servo_sweep: servo_sweep.cpp PCA9685.cpp
	g++ -o servo_sweep servo_sweep.cpp PCA9685.cpp -lwiringPi

servo_cmd: servo_cmd.cpp PCA9685.cpp
	g++ -o servo_cmd servo_cmd.cpp PCA9685.cpp -lwiringPi

clean:
	rm -rf trial1 servo servo_sweep servo_cmd sine


