#include "LightDriver.h"

LightClass::LightClass(const uint8_t CONTROL_PIN, const boolean IS_ACTIVE_HIGH)
{
	controlPin = CONTROL_PIN;
	pinLogicLevel = IS_ACTIVE_HIGH;
	pinMode(controlPin, OUTPUT);
	turnOff();
}

void LightClass::turnOn(void)
{
	if (pinLogicLevel)
	{
		digitalWrite(controlPin, HIGH);
	}
	else
	{
		digitalWrite(controlPin, LOW);
	}
	status = true;
}

void LightClass::turnOff(void)
{
	if (pinLogicLevel)
	{
		digitalWrite(controlPin, LOW);
	}
	else
	{
		digitalWrite(controlPin, HIGH);
	}
	status = false;
}

boolean LightClass::isLightOn()
{
	return status;
}
	