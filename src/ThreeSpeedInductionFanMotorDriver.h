#ifndef THREESPEEDINDUCTIONFANMOTORDRIVER_H
#define THREESPEEDINDUCTIONFANMOTORDRIVER_H

// This driver is intended to control a three speed fan motor.

#include <Arduino.h>

class ThreeSpeedInductionMotorClass
{
	public:
	
	ThreeSpeedInductionMotorClass(const uint8_t FIRST_SPEED_CONTROL_PIN, const boolean IS_FIRST_SPEED_ACTIVE_HIGH, const boolean IS_FIRST_SPEED_CUMULATIVE,
							      const uint8_t SECOND_SPEED_CONTROL_PIN, const boolean IS_SECOND_SPEED_ACTIVE_HIGH, const boolean IS_SECOND_SPEED_CUMULATIVE,
							      const uint8_t THIRD_SPEED_CONTROL_PIN, const boolean IS_THIRD_SPEED_ACTIVE_HIGH);
							 
	void setSpeed(uint8_t speed);
	void turnOff();
	void setFirstSpeed();
	void setSecondSpeed();
	void setThirdSpeed();
	uint8_t getSpeed(void);	
	
	private:
	
	uint8_t currentSpeed;
	uint8_t firstSpeedPin;
	uint8_t secondSpeedPin;
	uint8_t thirdSpeedPin;
	boolean firstSpeedLogicLevel;
	boolean secondSpeedLogicLevel;
	boolean thirdSpeedLogicLevel;
	boolean isFirstSpeedCumulative;
	boolean isSecondSpeedCumulative;
};

#endif