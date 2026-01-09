#include "ThreeSpeedInductionFanMotorDriver.h"

	
ThreeSpeedInductionMotorClass::ThreeSpeedInductionMotorClass(const uint8_t FIRST_SPEED_CONTROL_PIN, const boolean IS_FIRST_SPEED_ACTIVE_HIGH, const boolean IS_FIRST_SPEED_CUMULATIVE,
															 const uint8_t SECOND_SPEED_CONTROL_PIN, const boolean IS_SECOND_SPEED_ACTIVE_HIGH, const boolean IS_SECOND_SPEED_CUMULATIVE,
															 const uint8_t THIRD_SPEED_CONTROL_PIN, const boolean IS_THIRD_SPEED_ACTIVE_HIGH)
{
	firstSpeedPin = FIRST_SPEED_CONTROL_PIN;
	secondSpeedPin = SECOND_SPEED_CONTROL_PIN;
	thirdSpeedPin = THIRD_SPEED_CONTROL_PIN;
	firstSpeedLogicLevel = IS_FIRST_SPEED_ACTIVE_HIGH;
	secondSpeedLogicLevel = IS_SECOND_SPEED_ACTIVE_HIGH;
	thirdSpeedLogicLevel = IS_THIRD_SPEED_ACTIVE_HIGH;
	isFirstSpeedCumulative = IS_FIRST_SPEED_CUMULATIVE;
	isSecondSpeedCumulative = IS_SECOND_SPEED_CUMULATIVE;
	pinMode(firstSpeedPin, OUTPUT);
	pinMode(secondSpeedPin, OUTPUT);
	pinMode(thirdSpeedPin, OUTPUT);
	turnOff();
} 
						 
void ThreeSpeedInductionMotorClass::setSpeed(uint8_t speed)
{
	switch (speed)
	{
		case 0:
			turnOff();
			return;
		case 1:
			setFirstSpeed();
			return;
		case 2:
			setSecondSpeed();
			return;
		case 3:
		default:
			setThirdSpeed();
			return;
	}
}

void ThreeSpeedInductionMotorClass::turnOff()
{
	if (thirdSpeedLogicLevel)
	{
		digitalWrite(thirdSpeedPin, LOW);
	}
	else
	{
		digitalWrite(thirdSpeedPin, HIGH);
	}
	if (secondSpeedLogicLevel)
	{
		digitalWrite(secondSpeedPin, LOW);
	}
	else
	{
		digitalWrite(secondSpeedPin, HIGH);
	}
	if (firstSpeedLogicLevel)
	{
		digitalWrite(firstSpeedPin, LOW);
	}
	else
	{
		digitalWrite(firstSpeedPin, HIGH);
	}	
	currentSpeed = 0;
}

void ThreeSpeedInductionMotorClass::setFirstSpeed()
{
	if (currentSpeed == 1)
	{
		return;
	}
    if (thirdSpeedLogicLevel)
	{
		digitalWrite(thirdSpeedPin, LOW);
	}
	else
	{
		digitalWrite(thirdSpeedPin, HIGH);
	}
	if (secondSpeedLogicLevel)
	{
		digitalWrite(secondSpeedPin, LOW);
	}
	else
	{
		digitalWrite(secondSpeedPin, HIGH);
	}
	if (firstSpeedLogicLevel)
	{
		digitalWrite(firstSpeedPin, HIGH);
	}
	else
	{
		digitalWrite(firstSpeedPin, LOW);
	}	
	currentSpeed = 1;
}

void ThreeSpeedInductionMotorClass::setSecondSpeed()
{
	if (currentSpeed == 2)
	{
		return;
	}	
	if (isFirstSpeedCumulative)
	{
		if (currentSpeed < 2)
		{
			setFirstSpeed();
		}		
	}
	else
	{
		if (firstSpeedLogicLevel)
		{
			digitalWrite(firstSpeedPin, LOW);
		}
		else
		{
			digitalWrite(firstSpeedPin, HIGH);
		}
	}
	if (thirdSpeedLogicLevel)
	{
		digitalWrite(thirdSpeedPin, LOW);
	}
	else
	{
		digitalWrite(thirdSpeedPin, HIGH);
	}
	if (secondSpeedLogicLevel)
	{
		digitalWrite(secondSpeedPin, HIGH);
	}
	else
	{
		digitalWrite(secondSpeedPin, LOW);
	}
	currentSpeed = 2;
}

void ThreeSpeedInductionMotorClass::setThirdSpeed()
{
	if (currentSpeed == 3)
	{
		return;
	}	
	if (isSecondSpeedCumulative)
	{
		if (currentSpeed < 3)
		{
			setSecondSpeed();
		}
	}
	else
	{
		if (secondSpeedLogicLevel)
		{
			digitalWrite(secondSpeedPin, LOW);
		}
		else
		{
			digitalWrite(secondSpeedPin, HIGH);
		}
		if (isFirstSpeedCumulative)
		{
			if (currentSpeed < 2)
			{
				setFirstSpeed();
			}		
		}
		else
		{
			if (firstSpeedLogicLevel)
			{
				digitalWrite(firstSpeedPin, LOW);
			}
			else
			{
				digitalWrite(firstSpeedPin, HIGH);
			}
		}
	}
	if (thirdSpeedLogicLevel)
	{
		digitalWrite(thirdSpeedPin, HIGH);
	}
	else
	{
		digitalWrite(thirdSpeedPin, LOW);
	}
	currentSpeed = 3;
}

uint8_t ThreeSpeedInductionMotorClass::getSpeed(void)
{
	return currentSpeed;
}


