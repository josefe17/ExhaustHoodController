#ifndef EXTERNALLIGHTNINGINPUTDRIVER_H
#define EXTERNALLIGHTNINGINPUTDRIVER_H

// This driver is intended to detect changes in external lightning.

#include <Arduino.h>

class ExternalLightningInputClass
{
	public:
	
	ExternalLightningInputClass(const uint8_t INPUT_PIN, const boolean IS_ACTIVE_HIGH, const boolean IS_INTERNAL_PULLUP_ENABLED);
							      
	boolean isLightOn();
	boolean isLightOff();
	
	private:	
	uint8_t inputPin;
	boolean pinLogicLevel;
};

#endif