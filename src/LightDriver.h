#ifndef LIGHTDRIVER_H
#define LIGHTDRIVER_H

// This driver is intended to control exhaust hood lightning.

#include <Arduino.h>

class LightClass
{
	public:
	
	LightClass(const uint8_t CONTROL_PIN, const boolean IS_ACTIVE_HIGH);
							      
	void turnOn(void);
	void turnOff(void);
	boolean isLightOn();
	
	private:	
	uint8_t controlPin;
	boolean pinLogicLevel;
	boolean status;
};

#endif