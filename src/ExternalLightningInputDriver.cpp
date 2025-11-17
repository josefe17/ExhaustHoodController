#include "ExternalLightningInputDriver.h"

ExternalLightningInputClass::ExternalLightningInputClass(const uint8_t INPUT_PIN, const boolean IS_ACTIVE_HIGH, const boolean IS_INTERNAL_PULLUP_ENABLED)
{
	inputPin = INPUT_PIN;
	pinLogicLevel = IS_ACTIVE_HIGH;
	if (IS_INTERNAL_PULLUP_ENABLED)
	{
		pinMode(inputPin, INPUT_PULLUP);
	}
	else
	{
		pinMode(inputPin, INPUT);
	}
}

boolean ExternalLightningInputClass::isLightOn()
{
	if (pinLogicLevel)
	{
		return digitalRead(inputPin);
	}
	else
	{
		return ~digitalRead(inputPin);
	}
}

boolean ExternalLightningInputClass::isLightOff()
{
	if (pinLogicLevel)
	{
		return ~digitalRead(inputPin);
	}
	else
	{
		return digitalRead(inputPin);
	}
}	